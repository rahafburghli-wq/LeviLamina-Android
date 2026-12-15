#pragma once

// Compile-check-only replacement for LeviLamina's generated global Bedrock
// include aggregator. The full upstream header pulls in every generated
// Bedrock type and dozens of unrelated dependencies (EnTT, LevelDB, glm,
// RapidJSON, etc.). These four Android platform adapters only need the
// general LeviLamina export/type macros and the real function_ref declaration.
// All direct LeviLamina API headers remain the exact pinned upstream headers.
//
// This file lives only in port/check/include and is never copied into the
// upstream checkout or linked into a runtime build.

#include "ll/api/base/Macro.h"
#include "ll/api/base/StdInt.h"
#include "mc/platform/brstd/function_ref.h"

#define nsel_CONFIG_SELECT_EXPECTED 1
#include "nonstd/expected.hpp"
#include "fmt/format.h"
#include "fmt/std.h"

namespace nonstd {
template <class T, class... Args>
unexpected_type<T> make_unexpected(std::in_place_t, Args&&... args) {
    return make_unexpected<T>(T(std::forward<Args>(args)...));
}
} // namespace nonstd

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#ifndef MCAPI
#define MCAPI LL_SHARED_IMPORT
#endif
#ifndef MCNAPI
#define MCNAPI MCAPI
#endif
#ifndef MCTAPI
#define MCTAPI template <>
#endif
#ifndef MCFOLD
#define MCFOLD MCAPI
#endif
