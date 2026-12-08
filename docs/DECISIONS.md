# Decision log

Short entries, newest last: context, options considered, choice, and why.

## 001 - Language standard and build
- **Context:** practice project for a C++17 backup role; must build on Windows and Linux.
- **Options:** C++17 / C++20; Visual Studio .sln; CMake.
- **Choice:** C++17, CMake + presets (VS 2022 generator on Windows, GCC/Clang on Linux), dependencies via FetchContent.
- **Why:** C++17 is what the role uses daily; CMake is portable; FetchContent means no package manager to install.

## 002 - Compression and crypto libraries
- **Context:** need compression, authenticated encryption, password-based key derivation and a fast hash.
- **Options:** zstd / LZ4 for compression; OpenSSL (AES-256-GCM) / libsodium / Monocypher for crypto.
- **Choice:** zstd; Monocypher (XChaCha20-Poly1305, Argon2, BLAKE2b).
- **Why:** zstd gives a good ratio/speed trade-off with tunable levels. Monocypher is two C files and builds everywhere
  with no setup; the 24-byte nonce of XChaCha20 makes random nonces safe. AES-GCM via OpenSSL would be faster with
  AES-NI but adds a heavy dependency; worth mentioning as the production alternative.

## 003 - Server in Go
- **Context:** the role lists Go next to C++; backup has a client/storage split.
- **Choice:** storage server `vaultd` in Go, client in C++; own small binary protocol over TCP (docs/PROTOCOL.md).
- **Why:** practise Go where it fits best (network server, goroutine per connection) and practise sockets in C++.
