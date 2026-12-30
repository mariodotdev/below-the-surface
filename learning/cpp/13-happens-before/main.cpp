#include <iostream>
#include <thread>

int main() {
    int result{0};

    std::jthread worker{[&result] { result = 42; }};

    worker.join();

    std::cout << "Result: " << result << '\n';

    return result == 42 ? 0 : 1;
}