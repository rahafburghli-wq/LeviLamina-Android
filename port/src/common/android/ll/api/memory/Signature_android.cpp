#include "ll/api/memory/Signature.h"

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <span>

namespace ll::memory {

// Android ARM64 implementation of the byte-pattern matcher used by
// SignatureView. LeviLamina's platform-independent Signature.cpp owns the
// parsing, cache and logging; this function only searches the supplied span.
// Wildcards are represented by empty SignatureElement values.
void* SignatureView::uncachedResolve(std::span<std::byte> range) const {
    const std::size_t signatureSize = size();
    if (signatureSize == 0 || range.size() < signatureSize) {
        return nullptr;
    }

    const auto* const bytes = range.data();
    const std::size_t lastOffset = range.size() - signatureSize;

    for (std::size_t offset = 0; offset <= lastOffset; ++offset) {
        bool matched = true;

        for (std::size_t index = 0; index < signatureSize; ++index) {
            const SignatureElement element = (*this)[index];
            if (element.isWildcard()) {
                continue;
            }

            if (bytes[offset + index] != *element) {
                matched = false;
                break;
            }
        }

        if (matched) {
            return bytes + offset;
        }
    }

    return nullptr;
}

} // namespace ll::memory
