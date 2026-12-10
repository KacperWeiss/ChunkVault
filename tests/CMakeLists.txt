include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # match MSVC runtime
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(chunkvault_tests
  version_test.cpp
  dependencies_test.cpp
  config_test.cpp
  repository_test.cpp
  errors_test.cpp
)
target_link_libraries(chunkvault_tests PRIVATE
  chunkvault_core chunkvault_warnings zstd_wrapped monocypher GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(chunkvault_tests DISCOVERY_MODE PRE_TEST)
