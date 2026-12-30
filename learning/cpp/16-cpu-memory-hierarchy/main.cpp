#include <cstddef>
#include <cstdint>
#include <iostream>

int main() {
    constexpr std::size_t cache_line_bytes{64};

    alignas(cache_line_bytes) std::uint32_t values[32]{};

    static_assert(sizeof(std::uint32_t) == 4);

    std::cout << "Element size: " << sizeof(values[0]) << " bytes\n"
              << "Array size: " << sizeof(values) << " bytes\n"
              << "Base address: " << static_cast<const void*>(values) << '\n'
              << "Requested alignment: " << cache_line_bytes << " bytes\n\n";

    for (std::size_t i = 0; i < 32; ++i) {
        const std::size_t offset = i * sizeof(values[0]);

        const std::size_t line = offset / cache_line_bytes;

        std::cout << "Index: " << i << " | Offset: " << offset << " | Cache line: " << line << '\n';
    }

    return 0;
}