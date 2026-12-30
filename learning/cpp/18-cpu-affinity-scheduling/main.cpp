#include <atomic>
#include <barrier>
#include <cerrno>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <thread>
#include <sched.h>
#include <exception>
#include <latch>
#include <charconv>
#include <string_view>
#include <system_error>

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

struct Placement {
    const char* name;
    int cpu_a;
    int cpu_b;
};

int pin_current_thread(int cpu) {
    cpu_set_t set;

    CPU_ZERO(&set);
    CPU_SET(cpu, &set);

    if (sched_setaffinity(0, sizeof(set), &set) == -1) {
        return errno;
    }

    return 0;
}

bool run(const Placement& placement, int round, const char* layout, Counter& first,
         Counter& second) {
    first.store(0, std::memory_order_relaxed);
    second.store(0, std::memory_order_relaxed);

    int error_a{0};
    int error_b{0};

    int actual_a{-1};
    int actual_b{-1};

    Clock::time_point start;

    std::barrier gate{3, [&start]() noexcept { start = Clock::now(); }};

    auto worker = [&gate](Counter& counter, int cpu, int& error, int& actual_cpu) {
        error = pin_current_thread(cpu);

        actual_cpu = sched_getcpu();

        gate.arrive_and_wait();

        if (error != 0 || actual_cpu != cpu) {
            return;
        }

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
                worker(first, placement.cpu_a, error_a, actual_a);
            }
        }};

        t2 = std::jthread{[&] {
            launch.wait();

            if (!cancelled) {
                worker(second, placement.cpu_b, error_b, actual_b);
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

    if (error_a != 0 || error_b != 0 || actual_a != placement.cpu_a ||
        actual_b != placement.cpu_b) {
        std::cerr << "CPU affinity verification failed\n"
                  << "Worker A error: " << error_a << '\n'
                  << "Worker B error: " << error_b << '\n'
                  << "Observed CPUs: " << actual_a << ',' << actual_b << '\n';

        return false;
    }

    const auto a = first.load(std::memory_order_relaxed);
    const auto b = second.load(std::memory_order_relaxed);

    std::cout << round << ',' << placement.name << ',' << layout << ',' << actual_a << ','
              << actual_b << ',' << elapsed.count() << ',' << a << ',' << b << '\n';

    return a == iterations && b == iterations;
}

bool parse_cpu(std::string_view text, int& cpu) {
    if (text.empty()) {
        return false;
    }

    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), cpu);

    return error == std::errc{} && end == text.data() + text.size() && cpu >= 0 &&
           cpu < CPU_SETSIZE;
}

int main(int argc, char* argv[]) {
    int cpu{0};
    int sibling{0};
    int other{0};

    if (argc != 4 || !parse_cpu(argv[1], cpu) || !parse_cpu(argv[2], sibling) ||
        !parse_cpu(argv[3], other) || cpu == sibling || cpu == other || sibling == other) {
        std::cerr << "Usage: " << argv[0] << " <cpu> <smt-sibling> <different-core>\n";

        return 1;
    }

    cpu_set_t allowed;

    if (sched_getaffinity(0, sizeof(allowed), &allowed) == -1) {
        std::cerr << "Cannot read CPU affinity: " << errno << '\n';

        return 1;
    }

    if (!CPU_ISSET(cpu, &allowed) || !CPU_ISSET(sibling, &allowed) || !CPU_ISSET(other, &allowed)) {
        std::cerr << "Selected CPU is not allowed\n";

        return 1;
    }

    Adjacent adjacent;
    Separated separated;

    const Placement configurations[] = {
        {"same_cpu", cpu, cpu}, {"smt_siblings", cpu, sibling}, {"distinct_cores", cpu, other}};

    std::cout << "round,placement,layout,cpu_a,cpu_b,"
              << "elapsed_ns,counter_a,counter_b\n";

    for (const auto& config : configurations) {
        for (int round = 1; round <= 5; ++round) {
            bool ok;

            if (round % 2 == 1) {
                ok = run(config, round, "adjacent", adjacent.first, adjacent.second) &&
                     run(config, round, "separated", separated.first, separated.second);
            } else {
                ok = run(config, round, "separated", separated.first, separated.second) &&
                     run(config, round, "adjacent", adjacent.first, adjacent.second);
            }

            if (!ok) {
                return 1;
            }
        }
    }

    return 0;
}