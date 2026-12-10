#pragma once

#include <filesystem>

#include "chunkvault/config.h"

namespace chunkvault {

class Repository {
public:
    static Repository init(const std::filesystem::path& root, const Config& config = Config{});

    [[nodiscard]] static Repository open(const std::filesystem::path& root);

    [[nodiscard]] const std::filesystem::path& root() const noexcept;
    [[nodiscard]] const Config& config() const noexcept;

private:
    Repository(std::filesystem::path root, Config config);

    std::filesystem::path root_;
    Config config_;
};

}  // namespace chunkvault
