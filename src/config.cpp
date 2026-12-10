#include "chunkvault/config.h"

#include <stdexcept>

namespace chunkvault {

bool operator==(const Config& a, const Config& b) noexcept {
    return a.format_version == b.format_version && a.chunk_size == b.chunk_size &&
           a.compression == b.compression && a.compression_level == b.compression_level;
}

bool operator!=(const Config& a, const Config& b) noexcept {
    return !(a == b);
}

void validate_config(const Config& /*config*/) {
    throw std::logic_error("not implemented: validate_config");
}

std::string serialize_config(const Config& /*config*/) {
    throw std::logic_error("not implemented: serialize_config");
}

Config parse_config(std::string_view /*text*/) {
    throw std::logic_error("not implemented: parse_config");
}

}  // namespace chunkvault
