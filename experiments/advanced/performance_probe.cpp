#include "bts/linux.hpp"
#include <atomic>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>

namespace {
using Clock = std::chrono::steady_clock;
using Ns = std::chrono::nanoseconds;
void atomic_probe(bool shared, std::size_t count) {
    alignas(64) std::atomic<std::uint64_t> a{0};
    alignas(64) std::atomic<std::uint64_t> b{0};
    const auto start = Clock::now();
    auto increment = [count](std::atomic<std::uint64_t>& counter) {
        for (std::size_t i = 0; i < count; ++i) {
            counter.fetch_add(1, std::memory_order_relaxed);
        }
    };
    {
        std::jthread t1([&] { increment(a); });
        std::jthread t2([&] { increment(shared ? a : b); });
    }
    const auto elapsed = std::chrono::duration_cast<Ns>(Clock::now() - start).count();
    if (a.load() + b.load() != count * 2) {
        throw std::runtime_error("incorrect counter total");
    }
    std::cout << "elapsed_ns\n" << elapsed << '\n';
}
void allocation(bool reuse, std::size_t count) {
    std::vector<std::uint64_t> buffer(1024);
    std::uint64_t sum = 0;
    const auto start = Clock::now();
    for (std::size_t i = 0; i < count; ++i) {
        std::vector<std::uint64_t> fresh;
        if (!reuse) {
            fresh.resize(1024);
        }
        auto& current = reuse ? buffer : fresh;
        // Volatile accesses keep the memory operations observable.
        volatile std::uint64_t* data = current.data();
        for (std::size_t j = 0; j < current.size(); ++j) {
            data[j] = i + j;
            sum += data[j];
        }
    }
    const auto elapsed = std::chrono::duration_cast<Ns>(Clock::now() - start).count();
    std::cerr << "Checksum: " << sum << '\n';
    std::cout << "elapsed_ns\n" << elapsed << '\n';
}
void locality(bool row_major, std::size_t repetitions) {
    constexpr std::size_t side = 512;
    std::vector<std::uint64_t> matrix(side * side, 1);
    const volatile std::uint64_t* data = matrix.data();
    std::uint64_t sum = 0;
    const auto start = Clock::now();
    for (std::size_t round = 0; round < repetitions; ++round) {
        for (std::size_t i = 0; i < side; ++i) {
            for (std::size_t j = 0; j < side; ++j) {
                sum += data[row_major ? i * side + j : j * side + i];
            }
        }
    }
    const auto elapsed = std::chrono::duration_cast<Ns>(Clock::now() - start).count();
    if (sum != repetitions * side * side) {
        throw std::runtime_error("incorrect locality checksum");
    }
    std::cout << "elapsed_ns\n" << elapsed << '\n';
}
}
int main(int argc, char** argv) {
    try {
        if (argc != 3) {
            throw std::invalid_argument(
                "Usage: performance_probe shared|separate|allocate|reuse|row|column|burn count");
        }
        const std::string_view mode(argv[1]);
        const auto count = bts::number(argv[2], 10000000);
        if (mode == "shared" || mode == "separate") {
            atomic_probe(mode == "shared", count);
        } else if (mode == "allocate" || mode == "reuse") {
            if (count > 10000) {
                throw std::invalid_argument("allocation count exceeds limit");
            }
            allocation(mode == "reuse", count);
        } else if (mode == "row" || mode == "column") {
            if (count > 10000) {
                throw std::invalid_argument("locality count exceeds limit");
            }
            locality(mode == "row", count);
        } else if (mode == "burn") {
            if (count > 60000) {
                throw std::invalid_argument("burn duration exceeds limit");
            }
            const auto end = Clock::now() + std::chrono::milliseconds(count);
            std::cout << "READY" << std::endl;
            while (Clock::now() < end) {
                std::atomic_signal_fence(std::memory_order_seq_cst);
            }
        } else {
            throw std::invalid_argument("unknown mode");
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
