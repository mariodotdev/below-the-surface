#include <iostream>

int main() {
    int value{42};

    int* pointer{&value};
    int& reference{value};

    std::cout << "Value: " << value << '\n';
    std::cout << "Address of value: " << &value << '\n';
    std::cout << "Pointer value: " << pointer << '\n';
    std::cout << "Address of pointer: " << &pointer << '\n';
    std::cout << "Address via reference: " << &reference << '\n';

    *pointer = 73;

    std::cout << "After pointer modification: " << value << '\n';

    reference = 99;

    std::cout << "After reference modification: " << value << '\n';

    return 0;
}