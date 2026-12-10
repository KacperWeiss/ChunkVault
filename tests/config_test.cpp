#include "chunkvault/config.h"

#include <gtest/gtest.h>

namespace {
using chunkvault::Config;
using chunkvault::kMaxChunkSize;
using chunkvault::kMaxCompressionLevel;
using chunkvault::kMinChunkSize;
using chunkvault::kMinCompressionLevel;
}  // namespace

TEST(ConfigTest, DefaultMatchFormatMd) {
    const Config config{};

    EXPECT_EQ(config.format_version, 1u);
    EXPECT_EQ(config.chunk_size, 4u * 1024u * 1024u);
    EXPECT_EQ(config.compression, "zstd");
    EXPECT_EQ(config.compression_level, 3);
}

TEST(ConfigTest, DefaultsAreWithinLimits) {
    const Config config{};

    EXPECT_GE(config.chunk_size, kMinChunkSize);
    EXPECT_LE(config.chunk_size, kMaxChunkSize);

    EXPECT_GE(config.compression_level, kMinCompressionLevel);
    EXPECT_LE(config.compression_level, kMaxCompressionLevel);
}

TEST(ConfigTest, EqualConfigsCompareEqual) {
    const Config a{};
    const Config b = a;

    EXPECT_EQ(a, b);
}

TEST(ConfigTest, EachFieldAffectsEquality) {
    const Config base{};
    Config changed = base;

    changed.format_version = base.format_version + 1;
    EXPECT_NE(base, changed);

    changed = base;
    changed.chunk_size = base.chunk_size + 1;
    EXPECT_NE(base, changed);

    changed = base;
    changed.compression = base.compression + "1";
    EXPECT_NE(base, changed);

    changed = base;
    changed.compression_level = base.compression_level + 1;
    EXPECT_NE(base, changed);
}
