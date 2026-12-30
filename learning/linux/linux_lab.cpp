#include "bts/linux.hpp"
#include <array>
#include <csignal>
#include <fstream>
#include <iostream>
#include <string>
#include <sys/epoll.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>

namespace {
void elf() {
    std::ifstream in("/proc/self/exe", std::ios::binary);
    std::array<unsigned char, 5> header{};
    in.read(reinterpret_cast<char*>(header.data()), static_cast<std::streamsize>(header.size()));
    if (!in || header[0] != 0x7f || header[1] != 'E' || header[2] != 'L' || header[3] != 'F') {
        throw std::runtime_error("ELF signature missing");
    }
    std::cout << "ELF class: " << (header[4] == 2 ? "64-bit" : "32-bit") << '\n';
}
void descriptors() {
    std::array<int, 2> fds{};
    bts::check(pipe(fds.data()) == 0, "pipe");
    bts::Fd reader(fds[0]);
    bts::Fd writer(fds[1]);
    const char byte = 'X';
    bts::check(write(writer.get(), &byte, 1) == 1, "write");
    char received{};
    bts::check(read(reader.get(), &received, 1) == 1, "read");
    std::cout << "Received: " << received << '\n';
}
void processes() {
    const pid_t child = fork();
    bts::check(child >= 0, "fork");
    if (child == 0) {
        execl("/bin/true", "true", static_cast<char*>(nullptr));
        _exit(127);
    }
    int status{};
    pid_t waited{};
    do {
        waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);
    bts::check(waited == child, "waitpid");
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        throw std::runtime_error("child failed");
    }
    // A non-destructive signal probe: signal 0 does not deliver a signal.
    bts::check(kill(getpid(), 0) == 0, "signal probe");
    std::cout << "Child exit: 0\n";
}
void memory() {
    const long page = sysconf(_SC_PAGESIZE);
    if (page <= 0) {
        throw std::runtime_error("page size unavailable");
    }
    const auto size = static_cast<std::size_t>(page) * 4;
    rusage before{};
    rusage after{};
    bts::check(getrusage(RUSAGE_SELF, &before) == 0, "getrusage");
    void* region = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    bts::check(region != MAP_FAILED, "mmap");
    auto* bytes = static_cast<volatile char*>(region);
    for (std::size_t i = 0; i < size; i += static_cast<std::size_t>(page)) {
        bytes[i] = 'a';
    }
    const int result = getrusage(RUSAGE_SELF, &after);
    const int saved_errno = errno;
    bts::check(munmap(region, size) == 0, "munmap");
    errno = saved_errno;
    bts::check(result == 0, "getrusage");
    std::cout << "Pages touched: 4\nMinor faults delta: " << after.ru_minflt - before.ru_minflt
              << '\n';
}
void readiness() {
    std::array<int, 2> fds{};
    bts::check(pipe(fds.data()) == 0, "pipe");
    bts::Fd reader(fds[0]);
    bts::Fd writer(fds[1]);
    bts::Fd epoll(epoll_create1(EPOLL_CLOEXEC));
    epoll_event event{};
    event.events = EPOLLIN;
    event.data.fd = reader.get();
    bts::check(epoll_ctl(epoll.get(), EPOLL_CTL_ADD, reader.get(), &event) == 0, "epoll_ctl");
    const char value = 'R';
    bts::check(write(writer.get(), &value, 1) == 1, "write");
    epoll_event ready{};
    const int count = epoll_wait(epoll.get(), &ready, 1, 1000);
    if (count != 1 || (ready.events & EPOLLIN) == 0) {
        throw std::runtime_error("expected readable pipe");
    }
    char received{};
    bts::check(read(reader.get(), &received, 1) == 1, "read");
    std::cout << "Ready byte: " << received << '\n';
}
void observe() {
    std::ifstream status("/proc/self/status");
    std::string line;
    bool found = false;
    while (std::getline(status, line)) {
        if (line.starts_with("Threads:") || line.starts_with("VmRSS:") ||
            line.starts_with("voluntary_ctxt_switches:")) {
            std::cout << line << '\n';
            found = true;
        }
    }
    if (!found) {
        throw std::runtime_error("proc status unavailable");
    }
    std::cout << "Process status read\n";
}
}
int main(int argc, char** argv) {
    try {
        if (argc != 2) {
            throw std::invalid_argument("Usage: linux_lab elf|fd|process|memory|epoll|observe");
        }
        const std::string_view mode(argv[1]);
        if (mode == "elf") {
            elf();
        } else if (mode == "fd") {
            descriptors();
        } else if (mode == "process") {
            processes();
        } else if (mode == "memory") {
            memory();
        } else if (mode == "epoll") {
            readiness();
        } else if (mode == "observe") {
            observe();
        } else {
            throw std::invalid_argument("unknown mode");
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
