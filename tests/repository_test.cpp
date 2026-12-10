#include "chunkvault/repository.h"

#include <gtest/gtest.h>

#include <type_traits>

static_assert(!std::is_default_constructible_v<chunkvault::Repository>);
