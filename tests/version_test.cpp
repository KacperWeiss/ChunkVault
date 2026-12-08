#include "chunkvault/version.h"

#include <gtest/gtest.h>

TEST(Version, IsNotEmpty) { EXPECT_FALSE(chunkvault::version().empty()); }
