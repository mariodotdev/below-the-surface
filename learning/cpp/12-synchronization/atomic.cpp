#include <atomic>
#include <iostream>
#include <thread>

std::atomic<int> counter{0};

void increment() {
    for (int i = 0; i < 100'000; ++i) {
        counter.fetch_add(1);
    }
}

int main() {
    std::jthread first{increment};
    std::jthread second{increment};

    first.join();
    second.join();

    const int result = counter.load();

    std::cout << "Counter: " << result << '\n';

    return result == 200'000 ? 0 : 1;
}