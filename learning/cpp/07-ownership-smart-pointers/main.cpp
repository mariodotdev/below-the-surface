#include <iostream>
#include <memory>
#include <utility>

int main() {
    auto owner = std::make_unique<int>(42);

    int* observer = owner.get();

    std::cout << "Object value: " << *owner << '\n';
    std::cout << "Object address: " << owner.get() << '\n';

    auto new_owner = std::move(owner);

    std::cout << std::boolalpha;

    std::cout << "Original owner empty: " << (owner == nullptr) << '\n';

    std::cout << "New owner value: " << *new_owner << '\n';

    std::cout << "Object address after move: " << new_owner.get() << '\n';

    std::cout << "Observer value: " << *observer << '\n';

    observer = nullptr;
    new_owner.reset();

    std::cout << "New owner empty: " << (new_owner == nullptr) << '\n';

    return 0;
}