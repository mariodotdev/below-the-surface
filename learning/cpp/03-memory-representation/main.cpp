#include <cstdint>
#include <iostream>

int main() {
    std::uint32_t value{0x12345678};

    std::cout << "Value: " << value << '\n';
    std::cout << "Size: " << sizeof(value) << " bytes\n";

    return 0;
}