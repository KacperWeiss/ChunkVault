#include "chunkvault/errors.h"

#include <gtest/gtest.h>

#include <exception>
#include <stdexcept>
#include <type_traits>

namespace {
using chunkvault::ErrorCode;
using chunkvault::RepositoryError;
}  // namespace

// main() catches everything with one catch (const std::exception&), so this base class is part of
// the contract.
static_assert(std::is_base_of_v<std::runtime_error, RepositoryError>);

TEST(RepositoryErrorTest, CarriesCodeAndMessage) {
    const RepositoryError error(ErrorCode::NotFound, "no such path");

    EXPECT_EQ(error.code(), ErrorCode::NotFound);
    // what() returns const char*: EXPECT_STREQ compares the text, EXPECT_EQ would compare pointers.
    EXPECT_STREQ(error.what(), "no such path");
}

TEST(RepositoryErrorTest, IsCatchableAsStdException) {
    // EXPECT_THROW passes only if the exception is caught as the given type (here: the base class).
    EXPECT_THROW(throw RepositoryError(ErrorCode::InvalidConfig, "bad config"), std::exception);
}
