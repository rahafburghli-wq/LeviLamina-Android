#include "mc/platform/brstd/function_ref.h"
#include "ll/api/io/FileUtils.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <system_error>

namespace ll::inline utils::file_utils {
namespace fs = std::filesystem;

fs::path u8path(std::string_view src) {
    return fs::u8path(src.begin(), src.end());
}

std::optional<std::string> readFile(fs::path const& filePath, bool isBinary) {
    auto mode = std::ios::in;
    if (isBinary) {
        mode |= std::ios::binary;
    }

    std::ifstream input(filePath, mode);
    if (!input.is_open()) {
        return {};
    }

    std::string contents(
        std::istreambuf_iterator<char>(input),
        std::istreambuf_iterator<char>()
    );
    if (input.bad()) {
        return {};
    }
    return contents;
}

bool writeFile(fs::path const& filePath, std::string_view content, bool isBinary) {
    std::error_code ec;
    const auto parent = filePath.parent_path();
    if (!parent.empty()) {
        fs::create_directories(parent, ec);
        if (ec) {
            return false;
        }
    }

    auto mode = std::ios::out | std::ios::trunc;
    if (isBinary) {
        mode |= std::ios::binary;
    }

    std::ofstream output(filePath, mode);
    if (!output.is_open()) {
        return false;
    }

    output.write(content.data(), static_cast<std::streamsize>(content.size()));
    output.flush();
    return output.good();
}

std::optional<data::Version> getVersion(fs::path const&) {
    // Android ELF libraries do not carry the Windows VERSIONINFO resource
    // consumed by LeviLamina's Windows implementation. Do not invent a
    // package version from an ELF build-id.
    return {};
}

} // namespace ll::inline utils::file_utils
