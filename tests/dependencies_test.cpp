// Smoke tests: prove that the third-party libraries are wired into the build.
// Real compression/encryption code and its tests come on day 3 (docs/PLAN.md).
#include <gtest/gtest.h>
#include <zstd.h>

#include <monocypher.h>

#include <cstdint>
#include <string>
#include <vector>

TEST(Dependencies, ZstdLinks) {
  const std::string input(4096, 'a');
  std::vector<char> compressed(ZSTD_compressBound(input.size()));
  const size_t size =
      ZSTD_compress(compressed.data(), compressed.size(), input.data(), input.size(), 3);
  ASSERT_FALSE(ZSTD_isError(size));
  EXPECT_LT(size, input.size());
}

TEST(Dependencies, MonocypherLinks) {
  const std::uint8_t message[] = {'c', 'h', 'u', 'n', 'k'};
  std::uint8_t hash[32] = {};
  crypto_blake2b(hash, sizeof hash, message, sizeof message);
  std::uint8_t zeros[32] = {};
  EXPECT_NE(0, crypto_verify32(hash, zeros));
}
