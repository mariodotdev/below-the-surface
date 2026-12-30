#include <chrono>
#include <cstdio>
#include <iostream>
#include <thread>
#include <sys/resource.h>

int main() {
    using namespace std::chrono;

    rusage before{};
    rusage after{};

    if (getrusage(RUSAGE_THREAD, &before) == -1) {
        std::perror("getrusage");
        return 1;
    }

    const auto start = steady_clock::now();

    for (int i = 0; i < 20; ++i) {
        std::this_thread::sleep_for(1ms);
    }

    const auto elapsed = duration_cast<microseconds>(steady_clock::now() - start);

    if (getrusage(RUSAGE_THREAD, &after) == -1) {
        std::perror("getrusage");
        return 1;
    }

    std::cout << "Sleep requests: 20\n"
              << "Requested total: 20000 us\n"
              << "Elapsed time: " << elapsed.count() << " us\n"
              << "Voluntary context switches: " << after.ru_nvcsw - before.ru_nvcsw << '\n'
              << "Involuntary context switches: " << after.ru_nivcsw - before.ru_nivcsw << '\n';

    return 0;
}