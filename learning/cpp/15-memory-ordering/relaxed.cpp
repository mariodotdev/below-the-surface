#include <atomic>
#include <iostream>
#include <thread>

int main() {
    std::atomic<int> counter{0};

    auto increment = [&counter] {
        for (int i = 0; i < 100'000; ++i) {
            counter.fetch_add(1, std::memory_order_relaxed);
        }
    };

    std::jthread first{increment};
    std::jthread second{increment};

    first.join();
    second.join();

    const int result = counter.load(std::memory_order_relaxed);

    std::cout << "Counter: " << result << '\n';

    return result == 200'000 ? 0 : 1;
}