#pragma once
#include <cerrno>
#include <charconv>
#include <cstddef>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <utility>
#include <unistd.h>

namespace bts {
inline void check(bool ok, const char* message) {
    if (!ok) {
        throw std::system_error(errno, std::generic_category(), message);
    }
}
class Fd {
    int fd_;

  public:
    explicit Fd(int fd) : fd_(fd) {
        check(fd >= 0, "open descriptor");
    }
    ~Fd() {
        // Do not retry close after EINTR on Linux.
        if (fd_ >= 0) {
            (void)::close(fd_);
        }
    }
    Fd(Fd&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {
    }
    Fd(const Fd&) = delete;
    Fd& operator=(const Fd&) = delete;
    int get() const {
        return fd_;
    }
};
inline std::size_t number(std::string_view text, std::size_t maximum) {
    std::size_t value{};
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || end != text.data() + text.size() || value == 0 || value > maximum) {
        throw std::invalid_argument("positive integer out of range");
    }
    return value;
}
}
