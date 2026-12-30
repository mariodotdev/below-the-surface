#include <iostream>
#include <memory>

int main() {
    auto owner = std::make_shared<int>(42);

    std::weak_ptr<int> observer = owner;

    std::cout << std::boolalpha;

    std::cout << "Owners: " << owner.use_count() << '\n';

    {
        auto second_owner = owner;

        std::cout << "Owners: " << owner.use_count() << '\n';
        std::cout << "Shared value: " << *second_owner << '\n';
    }

    std::cout << "Owners: " << owner.use_count() << '\n';
    std::cout << "Observer expired: " << observer.expired() << '\n';

    owner.reset();

    std::cout << "Observer expired after reset: " << observer.expired() << '\n';

    if (auto locked = observer.lock()) {
        std::cout << "Value: " << *locked << '\n';
    } else {
        std::cout << "Object no longer exists\n";
    }

    return 0;
}