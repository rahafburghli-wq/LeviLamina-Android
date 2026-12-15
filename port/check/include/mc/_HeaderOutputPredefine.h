#pragma once

// Compile-check-only replacement for the generated Bedrock include aggregator.
// It keeps the real upstream platform/API headers in the include path while
// avoiding unrelated generated Minecraft types and third-party subsystems.

#include "ll/api/base/Macro.h"
#include "ll/api/base/StdInt.h"
#include "mc/platform/brstd/function_ref.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <thread>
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
