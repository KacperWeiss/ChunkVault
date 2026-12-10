#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace chunkvault {

// Limits from docs/FORMAT.md.
inline constexpr std::uint32_t kMinChunkSize = 64u * 1024u;          // 64 KiB
inline constexpr std::uint32_t kMaxChunkSize = 64u * 1024u * 1024u;  // 64 MiB
inline constexpr int kMinCompressionLevel = 1;
inline constexpr int kMaxCompressionLevel = 22;

// Repository settings - struct representing in-memory form of config file.
struct Config {
    std::uint32_t format_version = 1;
    std::uint32_t chunk_size = 4u * 1024u * 1024u;
    std::string compression = "zstd";
    int compression_level = 3;
};

// This project is done on C++17 so no default available, but gtest needs them
[[nodiscard]] bool operator==(const Config& a, const Config& b) noexcept;
[[nodiscard]] bool operator!=(const Config& a, const Config& b) noexcept;

// Throws RepositoryError{InvalidConfig} if any value is out of range
void validate_config(const Config& config);

// Config -> Text
[[nodiscard]] std::string serialize_config(const Config& config);
// Text (file) -> Config
[[nodiscard]] Config parse_config(std::string_view text);

}  // namespace chunkvault
