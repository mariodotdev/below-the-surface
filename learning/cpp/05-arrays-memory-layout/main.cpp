#include <array>
#include <iostream>

int main() {
    std::array<int, 3> samples{10, 20, 30};

    std::cout << "Copy loop:\n";

    for (auto n : samples) {
        ++n;
        std::cout << n << ' ';
    }

    std::cout << "\nOriginal array:\n";

    for (auto n : samples) {
        std::cout << n << ' ';
    }

    std::cout << "\nReference loop:\n";

    for (auto& n : samples) {
        ++n;
    }

    for (auto n : samples) {
        std::cout << n << ' ';
    }

    std::cout << "\nMemory addresses:\n";

    for (auto& n : samples) {
        std::cout << &n << '\n';
    }

    std::cout << "Array size: " << sizeof(samples) << " bytes\n";

    return 0;
}