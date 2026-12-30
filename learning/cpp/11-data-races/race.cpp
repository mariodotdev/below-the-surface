#include <iostream>
#include <thread>

int counter{0};

void increment() {
    for (int i = 0; i < 100'000; ++i) {
        ++counter;
    }
}

int main() {
    std::jthread first{increment};
    std::jthread second{increment};

    first.join();
    second.join();

    std::cout << "Counter: " << counter << '\n';

    return 0;
}