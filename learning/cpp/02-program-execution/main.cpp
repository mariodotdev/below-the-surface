#include <iostream>
#include <unistd.h>

int main() {
    int samples{1024};
    double delay_ms{1.0};
    bool finished{false};

    std::cout << "PID: " << getpid() << '\n';

    std::cout << "Samples: " << samples << '\n';
    std::cout << "Delay: " << delay_ms << " ms\n";

    std::cout << "Size of int: " << sizeof(samples) << " bytes\n";
    std::cout << "Size of double: " << sizeof(delay_ms) << " bytes\n";
    std::cout << "Size of bool: " << sizeof(finished) << " bytes\n";

    std::cout << "Press Enter to finish...\n";

    std::cin.get();

    if (!std::cin) {
        std::cerr << "Input ended before confirmation.\n";
        return 1;
    }

    finished = true;

    std::cout << "Finished: " << std::boolalpha << finished << '\n';

    return 0;
}