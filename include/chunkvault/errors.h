#pragma once

#include <stdexcept>
#include <string>

namespace chunkvault {

enum class ErrorCode {
    NotFound,            // Path doesn't exist
    NotARepository,      // No config, incomplete layout etc.
    AlreadyExists,       // Init on already existing repo (non-empty directory/file)
    UnsupportedVersion,  // format_version different than current version
    InvalidConfig,       // config is bad or broken
};

class RepositoryError : public std::runtime_error {
public:
    RepositoryError(ErrorCode code, const std::string& message)
        : std::runtime_error(message), code_(code) {
    }

    [[nodiscard]] ErrorCode code() const noexcept {
        return code_;
    }

private:
    ErrorCode code_;
};

}  // namespace chunkvault
