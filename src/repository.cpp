#include "chunkvault/repository.h"

#include <stdexcept>
#include <utility>

namespace chunkvault {

namespace fs = std::filesystem;

Repository::Repository(fs::path root, Config config)
    : root_(std::move(root)), config_(std::move(config)) {
}

Repository Repository::init(const fs::path& /*root*/, const Config& /*config*/) {
    throw std::logic_error("not implemented: Repository::init");
}

Repository Repository::open(const fs::path& /*root*/) {
    throw std::logic_error("not implemented: Repository::open");
}

const fs::path& Repository::root() const noexcept {
    return root_;
}

const Config& Repository::config() const noexcept {
    return config_;
}

}  // namespace chunkvault
