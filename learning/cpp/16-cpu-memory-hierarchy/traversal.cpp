#include <cstddef>
#include <cstdint>
#include <iostream>

constexpr std::size_t rows{4};
constexpr std::size_t cols{16};
constexpr std::size_t cache_line_bytes{64};

alignas(cache_line_bytes) std::uint32_t matrix[rows][cols]{};

std::size_t count_transitions(bool row_major) {
    std::size_t transitions{0};
    std::size_t previous_line{0};

    for (std::size_t i = 0; i < rows * cols; ++i) {
        const std::size_t row = row_major ? i / cols : i % rows;

        const std::size_t col = row_major ? i % cols : i / rows;

        const std::size_t offset = row * sizeof(matrix[0]) + col * sizeof(matrix[0][0]);

        const std::size_t line = offset / cache_line_bytes;

        if (i != 0 && line != previous_line) {
            ++transitions;
        }

        previous_line = line;
    }

    return transitions;
}

int main() {
    std::cout << "Matrix size: " << sizeof(matrix) << " bytes\n"
              << "Row-major transitions: " << count_transitions(true) << '\n'
              << "Column-major transitions: " << count_transitions(false) << '\n';

    return 0;
}