#pragma once

namespace ll::reflection {

// Version.h requires only the primary template declaration to declare its
// Version serializer specialization. The full reflection implementation is
// outside the scope of this platform-adapter compile check.
template <class T, class J = void>
struct Serializer {};

} // namespace ll::reflection
