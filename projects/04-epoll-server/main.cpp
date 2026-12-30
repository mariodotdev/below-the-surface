#include "bts/linux.hpp"
#include <array>
#include <cstdint>
#include <iostream>
#include <memory>
#include <netinet/in.h>
#include <string>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unordered_map>

namespace {
struct Client {
    explicit Client(bts::Fd&& fd) : socket(std::move(fd)) {
    }
    bts::Fd socket;
    std::string data;
    std::size_t sent = 0;
    bool responding = false;
};
void watch(int epoll, int fd, std::uint32_t events, int op) {
    epoll_event event{};
    event.events = events;
    event.data.fd = fd;
    bts::check(epoll_ctl(epoll, op, fd, &event) == 0, "epoll_ctl");
}
}
int main(int argc, char** argv) {
    try {
        if (argc != 3) {
            throw std::invalid_argument("Usage: epoll_server port_or_zero request_count");
        }
        const auto port = std::string_view(argv[1]) == "0" ? 0 : bts::number(argv[1], 65535);
        const auto limit = bts::number(argv[2], 1000);
        bts::Fd listener(socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0));
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        address.sin_port = htons(static_cast<std::uint16_t>(port));
        bts::check(bind(listener.get(), reinterpret_cast<sockaddr*>(&address), sizeof(address)) ==
                       0,
                   "bind loopback");
        bts::check(listen(listener.get(), 32) == 0, "listen");
        socklen_t address_size = sizeof(address);
        bts::check(
            getsockname(listener.get(), reinterpret_cast<sockaddr*>(&address), &address_size) == 0,
            "getsockname");
        bts::Fd poller(epoll_create1(EPOLL_CLOEXEC));
        watch(poller.get(), listener.get(), EPOLLIN, EPOLL_CTL_ADD);
        std::unordered_map<int, std::unique_ptr<Client>> clients;
        std::cout << "PORT: " << ntohs(address.sin_port) << std::endl;
        std::size_t completed = 0;
        std::array<epoll_event, 32> events{};
        while (completed < limit) {
            const int count =
                epoll_wait(poller.get(), events.data(), static_cast<int>(events.size()), 5000);
            if (count == 0) {
                throw std::runtime_error("idle timeout");
            }
            if (count < 0 && errno == EINTR) {
                continue;
            }
            bts::check(count >= 0, "epoll_wait");
            for (int i = 0; i < count && completed < limit; ++i) {
                const auto& event = events[static_cast<std::size_t>(i)];
                const int fd = event.data.fd;
                if (fd == listener.get()) {
                    const int connected =
                        accept4(fd, nullptr, nullptr, SOCK_NONBLOCK | SOCK_CLOEXEC);
                    if (connected < 0 && (errno == EAGAIN || errno == EINTR)) {
                        continue;
                    }
                    bts::check(connected >= 0, "accept");
                    // Ownership is established before registration.
                    bts::Fd owned(connected);
                    auto client = std::make_unique<Client>(std::move(owned));
                    if (clients.size() >= 64) {
                        continue;
                    }
                    watch(poller.get(), connected, EPOLLIN | EPOLLRDHUP, EPOLL_CTL_ADD);
                    clients.emplace(connected, std::move(client));
                    continue;
                }
                auto it = clients.find(fd);
                if (it == clients.end()) {
                    continue;
                }
                auto& client = *it->second;
                if (!client.responding) {
                    std::array<char, 1024> buffer{};
                    const auto received = recv(fd, buffer.data(), buffer.size(), 0);
                    if (received <= 0) {
                        if (received < 0 && (errno == EAGAIN || errno == EINTR)) {
                            continue;
                        }
                        clients.erase(it);
                        continue;
                    }
                    client.data.append(buffer.data(), static_cast<std::size_t>(received));
                    const auto newline = client.data.find('\n');
                    if (client.data.size() > 4096) {
                        clients.erase(it);
                        continue;
                    }
                    if (newline != std::string::npos) {
                        client.data.resize(newline + 1);
                        client.responding = true;
                        watch(poller.get(), fd, EPOLLOUT, EPOLL_CTL_MOD);
                    }
                } else {
                    const auto sent = send(fd, client.data.data() + client.sent,
                                           client.data.size() - client.sent, MSG_NOSIGNAL);
                    if (sent <= 0) {
                        if (sent < 0 && (errno == EAGAIN || errno == EINTR)) {
                            continue;
                        }
                        clients.erase(it);
                        continue;
                    }
                    client.sent += static_cast<std::size_t>(sent);
                    if (client.sent == client.data.size()) {
                        ++completed;
                        clients.erase(it);
                    }
                }
            }
        }
        std::cout << "Completed: " << completed << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
