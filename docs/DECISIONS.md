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

## 004 - Repository errors: exception with an error code
- **Context:** `Repository::init/open` can fail in several distinguishable ways (missing path, foreign directory,
  existing repository, unknown format version, invalid config); tests must tell them apart.
- **Options:** (A) exception `RepositoryError` carrying `enum class Errc`; (B) hand-written `Result<T, Error>`
  (no `std::expected` in C++17); (C) `std::optional<Repository>`.
- **Choice:** A. `Errc { NotFound, NotARepository, AlreadyExists, UnsupportedVersion, InvalidConfig }`;
  `Repository` has a private constructor, so an object only exists via a successful `init`/`open`.
- **Why:** a failure to open the repository aborts the whole command and no caller can recover locally, so it is
  exceptional; keeps the "a Repository is always valid" invariant. C loses the reason; B adds a lot of code for no
  gain here. `optional`/result types stay for expected outcomes (e.g. "chunk already exists").

## 005 - config file: marker line, strict parser, crypto fields later
- **Context:** `open` must reject foreign directories; a bare `config` file is not enough (`.git/` has one too).
- **Choice:**
  - First line is the fixed marker `chunkvault-repository`, then `format_version=1`, then the other keys.
  - Strict parser: unknown key, duplicate key, missing required key, spaces around `=`, empty value, trailing
    garbage after a number and `\r\n` line endings are all `InvalidConfig`. Integers parsed with `std::from_chars`.
  - Written in binary mode with `\n` line endings.
  - Day 1 writes only `format_version`, `chunk_size`, `compression`, `compression_level`; `kdf_*` and `key_check`
    are added on day 4 (encryption). `format_version` stays 1: no repository exists yet.
  - Validation: `chunk_size` 64 KiB-64 MiB (power of two not required), `compression` in {`none`, `zstd`},
    `compression_level` 1-22.
- **Why:** format evolution is governed by `format_version`, not by parser leniency; a strict parser makes
  corruption and hand edits fail loudly. Placeholders for crypto fields would force the parser to accept invalid
  values.

## 006 - Repository::init target and write order
- **Context:** `init` must never overwrite an existing repository or user data, and an interrupted `init` must not
  look like a valid repository.
- **Choice:** `init` accepts a path that does not exist or is an empty directory; anything else is `AlreadyExists`.
  Order: create `chunks/`, `snapshots/`, `tmp/` → write `tmp/config.tmp` → rename to `config` (last step).
  A leftover from an interrupted `init` (no `config`) makes `open` fail with `NotARepository` and `init` fail with
  `AlreadyExists`; the user cleans it up by hand.
- **Why:** the presence of `config` is the commit point of `init`. Full durability (fsync, `atomic_write`) comes on
  day 7.
