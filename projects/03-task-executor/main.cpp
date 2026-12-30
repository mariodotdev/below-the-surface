#include "bts/linux.hpp"
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main(int argc, char** argv) {
    try {
        if (argc != 3) {
            throw std::invalid_argument("Usage: task_executor workers jobs");
        }
        const auto workers = bts::number(argv[1], 32);
        const auto jobs = bts::number(argv[2], 100000);
        std::deque<std::size_t> queue;
        std::mutex mutex;
        std::condition_variable ready;
        std::uint64_t total = 0;
        bool closed = false;
        std::vector<std::jthread> pool;
        auto consume = [&] {
            while (true) {
                std::size_t job{};
                {
                    std::unique_lock lock(mutex);
                    ready.wait(lock, [&] { return closed || !queue.empty(); });
                    if (queue.empty()) {
                        return;
                    }
                    job = queue.front();
                    queue.pop_front();
                }
                const auto result = static_cast<std::uint64_t>(job) * job;
                const std::lock_guard lock(mutex);
                total += result;
            }
        };
        auto close = [&] {
            {
                const std::lock_guard lock(mutex);
                closed = true;
            }
            ready.notify_all();
        };
        try {
            for (std::size_t i = 0; i < workers; ++i) {
                pool.emplace_back(consume);
            }
            for (std::size_t i = 1; i <= jobs; ++i) {
                {
                    const std::lock_guard lock(mutex);
                    queue.push_back(i);
                }
                ready.notify_one();
            }
        } catch (...) {
            close();
            throw;
        }
        close();
        pool.clear();
        const auto n = static_cast<std::uint64_t>(jobs);
        const auto expected = n * (n + 1) * (2 * n + 1) / 6;
        std::cout << "Jobs: " << jobs << "\nSum of squares: " << total << '\n';
        return total == expected ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
