#include <atomic>
#include <iostream>
#include <thread>

int main() {
    int payload{0};

    std::atomic<bool> ready{false};

    std::jthread producer{[&payload, &ready] {
        payload = 42;

        ready.store(true, std::memory_order_release);

        ready.notify_one();
    }};

    ready.wait(false, std::memory_order_acquire);

    const int result = payload;

    std::cout << "Received payload: " << result << '\n';

    producer.join();

    return result == 42 ? 0 : 1;
}