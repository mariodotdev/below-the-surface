#include <iostream>
#include <memory>

struct Trace {
    const char* name;

    explicit Trace(const char* label) : name{label} {
        std::cout << "Construct: " << name << '\n';
    }

    ~Trace() {
        std::cout << "Destroy: " << name << '\n';
    }
};

int main() {
    Trace outer{"outer"};

    {
        Trace inner{"inner"};

        auto owned = std::make_unique<Trace>("dynamic");

        std::cout << "Leaving inner scope\n";
    }

    std::cout << "Leaving main\n";

    return 0;
}