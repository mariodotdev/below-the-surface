#include "bts/linux.hpp"
#include <chrono>
#include <iostream>
#include <thread>

int main(int argc, char** argv) {
    try {
        if (argc != 4) {
            throw std::invalid_argument(
                "Usage: periodic_scheduler relative|absolute samples period_us");
        }
        const std::string_view mode(argv[1]);
        if (mode != "relative" && mode != "absolute") {
            throw std::invalid_argument("invalid scheduling mode");
        }
        const auto count = bts::number(argv[2], 100000);
        const auto period = std::chrono::microseconds(bts::number(argv[3], 1000000));
        if (period * static_cast<long>(count) > std::chrono::minutes(10)) {
            throw std::invalid_argument("requested run exceeds ten minutes");
        }
        using Clock = std::chrono::steady_clock;
        const auto start = Clock::now();
        auto previous = start;
        std::cout << "sample,elapsed_ns,lateness_ns,drift_ns\n";
        for (std::size_t i = 1; i <= count; ++i) {
            const auto ideal = start + period * static_cast<long>(i);
            const auto deadline = mode == "absolute" ? ideal : previous + period;
            std::this_thread::sleep_until(deadline);
            const auto now = Clock::now();
            using Ns = std::chrono::nanoseconds;
            std::cout << i << ',' << std::chrono::duration_cast<Ns>(now - previous).count() << ','
                      << std::chrono::duration_cast<Ns>(now - deadline).count() << ','
                      << std::chrono::duration_cast<Ns>(now - ideal).count() << '\n';
            previous = now;
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
