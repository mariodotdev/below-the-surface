#include <chrono>
#include <cstdio>
#include <iostream>
#include <thread>
#include <time.h>

int main() {
    using namespace std::chrono;
    using Clock = steady_clock;

    std::cout << "C++ clock period: " << Clock::period::num << '/' << Clock::period::den
              << " seconds\n";

    timespec resolution{};

    if (clock_getres(CLOCK_MONOTONIC, &resolution) == -1) {
        std::perror("clock_getres");
        return 1;
    }

    std::cout << "Linux monotonic clock resolution: " << resolution.tv_sec << " s + "
              << resolution.tv_nsec << " ns\n";

    auto previous = Clock::now();
    auto minimum = nanoseconds::max();
    int zero_intervals{0};

    for (int i = 0; i < 10000; ++i) {
        const auto current = Clock::now();

        const auto delta = duration_cast<nanoseconds>(current - previous);

        if (delta.count() == 0) {
            ++zero_intervals;
        }

        if (delta.count() > 0 && delta < minimum) {
            minimum = delta;
        }

        previous = current;
    }

    if (minimum != nanoseconds::max()) {
        std::cout << "Minimum observed positive interval: " << minimum.count() << " ns\n";
    }

    std::cout << "Zero intervals: " << zero_intervals << '\n';

    std::cout << "\nRequested delay: 1 ms\n";

    for (int i = 0; i < 5; ++i) {
        const auto start = Clock::now();

        std::this_thread::sleep_for(1ms);

        const auto elapsed = duration_cast<nanoseconds>(Clock::now() - start);

        std::cout << "Sample " << i + 1 << ": " << elapsed.count() << " ns\n";
    }

    return 0;
}