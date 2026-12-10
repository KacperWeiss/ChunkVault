cmake_minimum_required(VERSION 3.25)
project(chunkvault VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CHUNKVAULT_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)
option(CHUNKVAULT_BUILD_TESTS "Build unit tests" ON)
set(CHUNKVAULT_SANITIZE "" CACHE STRING "Sanitizer for GCC/Clang builds: empty, address or thread")

find_package(Threads REQUIRED)

# Shared warning flags, linked privately by every target of ours (not by third-party code).
add_library(chunkvault_warnings INTERFACE)
if(MSVC)
  target_compile_options(chunkvault_warnings INTERFACE /W4 /permissive- /utf-8
    $<$<BOOL:${CHUNKVAULT_WARNINGS_AS_ERRORS}>:/WX>)
else()
  target_compile_options(chunkvault_warnings INTERFACE -Wall -Wextra -Wpedantic -Wconversion -Wshadow
    $<$<BOOL:${CHUNKVAULT_WARNINGS_AS_ERRORS}>:-Werror>)
  if(CHUNKVAULT_SANITIZE)
    target_compile_options(chunkvault_warnings INTERFACE -fsanitize=${CHUNKVAULT_SANITIZE} -fno-omit-frame-pointer)
    target_link_options(chunkvault_warnings INTERFACE -fsanitize=${CHUNKVAULT_SANITIZE})
  endif()
endif()

include(cmake/Dependencies.cmake)   # zstd, Monocypher

# Core library: all logic lives here so it can be unit-tested.
add_library(chunkvault_core
  src/version.cpp
  src/config.cpp
  src/repository.cpp
)
target_include_directories(chunkvault_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(chunkvault_core
  PUBLIC Threads::Threads
  PRIVATE chunkvault_warnings zstd_wrapped monocypher)
if(WIN32)
  target_link_libraries(chunkvault_core PRIVATE ws2_32)   # Winsock, for the network client (day 6)
endif()

# Thin executable: parse arguments, call the library, print results.
add_executable(chunkvault app/main.cpp)
target_link_libraries(chunkvault PRIVATE chunkvault_core chunkvault_warnings)

if(CHUNKVAULT_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
