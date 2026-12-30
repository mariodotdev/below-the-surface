#include <chrono>
#include <iostream>

int main() {
    using namespace std::chrono;

    const milliseconds delay{1};

    const auto us = duration_cast<microseconds>(delay);
    const auto ns = duration_cast<nanoseconds>(delay);

    std::cout << "Milliseconds: " << delay.count() << '\n';
    std::cout << "Microseconds: " << us.count() << '\n';
    std::cout << "Nanoseconds: " << ns.count() << '\n';

    const microseconds fractional{1500};
    const auto whole_ms = duration_cast<milliseconds>(fractional);

    std::cout << "1500 us in whole milliseconds: " << whole_ms.count() << '\n';

    std::cout << std::boolalpha;
    std::cout << "Steady clock: " << steady_clock::is_steady << '\n';

    const auto start = steady_clock::now();
    const auto end = steady_clock::now();

    const auto elapsed = duration_cast<nanoseconds>(end - start);

    std::cout << "Observed interval: " << elapsed.count() << " ns\n";

    return 0;
}