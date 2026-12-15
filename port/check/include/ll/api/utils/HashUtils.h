#pragma once

#include <cstddef>
#include <utility>

namespace ll::inline utils::hash_utils {

class HashCombiner {
public:
    explicit HashCombiner(std::size_t = 0) noexcept {}

    template <class T>
    constexpr HashCombiner& add(T const&) noexcept {
        return *this;
    }

    template <class Range>
    constexpr HashCombiner& addRange(Range&&) noexcept {
        return *this;
    }

    constexpr operator std::size_t() const noexcept {
        return 0;
    }
};

} // namespace ll::inline utils::hash_utils
