#pragma once

#include <cstddef>
#include <functional>
#include <string_view>
#include <utility>

namespace ll::inline utils::string_utils {

constexpr unsigned char digitFromChar(char value) noexcept {
    if (value >= '0' && value <= '9') return static_cast<unsigned char>(value - '0');
    if (value >= 'a' && value <= 'f') return static_cast<unsigned char>(value - 'a' + 10);
    if (value >= 'A' && value <= 'F') return static_cast<unsigned char>(value - 'A' + 10);
    return 0;
}

template <class Fn>
constexpr void splitByPattern(
    Fn&& callback,
    std::string_view value,
    std::string_view separator,
    bool keepEmpty = false
) {
    if (separator.empty()) {
        if (keepEmpty || !value.empty()) {
            (void)std::invoke(std::forward<Fn>(callback), value);
        }
        return;
    }

    std::size_t cursor = 0;
    for (;;) {
        const auto next = value.find(separator, cursor);
        const auto part = value.substr(
            cursor,
            next == std::string_view::npos ? value.size() - cursor : next - cursor
        );

        if (keepEmpty || !part.empty()) {
            if (!std::invoke(std::forward<Fn>(callback), part)) return;
        }

        if (next == std::string_view::npos) return;
        cursor = next + separator.size();
    }
}

} // namespace ll::inline utils::string_utils
