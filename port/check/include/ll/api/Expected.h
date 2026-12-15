#pragma once

#include <optional>
#include <system_error>
#include <utility>

namespace ll {

class Error {};

struct CompileCheckUnexpected {};

template <class T = void>
class Expected {
public:
    Expected() = default;
    Expected(T const&) {}
    Expected(T&&) {}
    Expected(CompileCheckUnexpected) {}

    explicit operator bool() const noexcept { return true; }
    T& operator*() noexcept { return *mValue; }
    T const& operator*() const noexcept { return *mValue; }

private:
    std::optional<T> mValue;
};

template <>
class Expected<void> {
public:
    Expected() = default;
    Expected(CompileCheckUnexpected) {}
    explicit operator bool() const noexcept { return true; }
};

inline CompileCheckUnexpected makeErrorCodeError(std::error_code) { return {}; }
inline CompileCheckUnexpected makeErrorCodeError(std::errc) { return {}; }
inline CompileCheckUnexpected makeDeserStringTypeError() { return {}; }

} // namespace ll
