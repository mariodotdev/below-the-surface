#include <iostream>
#include <mutex>
#include <thread>

int counter{0};

std::mutex counter_mutex;

void increment() {
    for (int i = 0; i < 100'000; ++i) {
        std::lock_guard<std::mutex> lock{counter_mutex};

        ++counter;
    }
}

int main() {
    std::jthread first{increment};
    std::jthread second{increment};

    first.join();
    second.join();

    std::cout << "Counter: " << counter << '\n';

    return counter == 200'000 ? 0 : 1;
}