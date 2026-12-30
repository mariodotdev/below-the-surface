#include <atomic>
#include <barrier>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <thread>
#include <exception>
#include <latch>

constexpr std::size_t cache_line_bytes{64};
constexpr std::uint64_t iterations{2'000'000};

using Counter = std::atomic<std::uint64_t>;
using Clock = std::chrono::steady_clock;

struct alignas(cache_line_bytes) Adjacent {
    Counter first{0};
    Counter second{0};
};

struct Separated {
    alignas(cache_line_bytes) Counter first{0};
    alignas(cache_line_bytes) Counter second{0};
};

static_assert(Counter::is_always_lock_free);

static_assert(offsetof(Adjacent, second) + sizeof(Counter) <= cache_line_bytes);

static_assert(offsetof(Separated, second) >= cache_line_bytes);

bool run(int round, const char* mode, Counter& first, Counter& second) {
    first.store(0, std::memory_order_relaxed);
    second.store(0, std::memory_order_relaxed);

    Clock::time_point start;

    std::barrier gate{3, [&start]() noexcept { start = Clock::now(); }};

    auto increment = [&gate](Counter& counter) {
        gate.arrive_and_wait();

        for (std::uint64_t i = 0; i < iterations; ++i) {
            counter.fetch_add(1, std::memory_order_relaxed);
        }
    };

    std::latch launch{1};
    bool cancelled{false};

    std::jthread t1;
    std::jthread t2;

    try {
        t1 = std::jthread{[&] {
            launch.wait();

            if (!cancelled) {
                increment(first);
            }
        }};

        t2 = std::jthread{[&] {
            launch.wait();

            if (!cancelled) {
                increment(second);
            }
        }};
    } catch (const std::exception& error) {
        cancelled = true;
        launch.count_down();

        std::cerr << "Thread creation failed: " << error.what() << '\n';

        return false;
    }

    launch.count_down();

    gate.arrive_and_wait();

    t1.join();
    t2.join();

    const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - start);

    const auto a = first.load(std::memory_order_relaxed);
    const auto b = second.load(std::memory_order_relaxed);

    std::cout << round << ',' << mode << ',' << elapsed.count() << ',' << a << ',' << b << '\n';

    return a == iterations && b == iterations;
}

int main() {
    Adjacent adjacent;
    Separated separated;

    std::cerr << "Adjacent size: " << sizeof(Adjacent) << '\n'
              << "Adjacent second offset: " << offsetof(Adjacent, second) << '\n'
              << "Separated size: " << sizeof(Separated) << '\n'
              << "Separated second offset: " << offsetof(Separated, second) << '\n';

    std::cout << "round,layout,elapsed_ns,counter_a,counter_b\n";

    for (int round = 1; round <= 5; ++round) {
        bool ok;

        if (round % 2 == 1) {
            ok = run(round, "adjacent", adjacent.first, adjacent.second) &&
                 run(round, "separated", separated.first, separated.second);
        } else {
            ok = run(round, "separated", separated.first, separated.second) &&
                 run(round, "adjacent", adjacent.first, adjacent.second);
        }

        if (!ok) {
            return 1;
        }
    }

    return 0;
}