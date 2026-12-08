# Third-party dependencies, fetched at configure time and built statically.
# Kept out of chunkvault_warnings on purpose: we don't fix warnings in other people's code.
include(FetchContent)

# --- zstd: compression -------------------------------------------------------
set(ZSTD_BUILD_PROGRAMS OFF CACHE BOOL "" FORCE)
set(ZSTD_BUILD_SHARED   OFF CACHE BOOL "" FORCE)
set(ZSTD_BUILD_STATIC   ON  CACHE BOOL "" FORCE)
set(ZSTD_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(ZSTD_LEGACY_SUPPORT OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  zstd
  URL https://github.com/facebook/zstd/releases/download/v1.5.7/zstd-1.5.7.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  SOURCE_SUBDIR build/cmake
)
FetchContent_MakeAvailable(zstd)
# zstd's CMake target doesn't export its include directory to consumers, and it can't be
# added to libzstd_static itself (zstd installs that target), so wrap it.
add_library(zstd_wrapped INTERFACE)
target_link_libraries(zstd_wrapped INTERFACE libzstd_static)
target_include_directories(zstd_wrapped INTERFACE ${zstd_SOURCE_DIR}/lib)

# --- Monocypher: authenticated encryption, key derivation, hashing -----------
# Two C files, no build system needed. Gives XChaCha20-Poly1305 (AEAD),
# Argon2 (password -> key) and BLAKE2b (chunk hashes).
FetchContent_Declare(
  monocypher
  URL https://monocypher.org/download/monocypher-4.0.2.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(monocypher)
add_library(monocypher STATIC ${monocypher_SOURCE_DIR}/src/monocypher.c)
target_include_directories(monocypher PUBLIC ${monocypher_SOURCE_DIR}/src)
