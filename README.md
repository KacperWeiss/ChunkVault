# ChunkVault

[![CI](https://github.com/KacperWeiss/ChunkVault/actions/workflows/ci.yml/badge.svg)](https://github.com/KacperWeiss/ChunkVault/actions/workflows/ci.yml)

A small deduplicating, compressed and encrypted backup engine: a **C++17** client with a multithreaded pipeline and a
storage server written in **Go**. A learning project about the core problems of backup software: moving a lot of data
fast, safely and in a way that survives crashes.

> Status: work in progress (December 2026). See [docs/PLAN.md](docs/PLAN.md).

## Features (planned)
- Content split into chunks, identified by a keyed BLAKE2b hash, stored once (deduplication).
- zstd compression, XChaCha20-Poly1305 authenticated encryption, Argon2 key derivation from a password.
- Multithreaded pipeline (reader → workers → writer) with bounded queues and backpressure.
- Crash-consistent writes (temp file, flush, atomic rename) and a `verify` command.
- `vaultd`: a Go storage server with a small binary protocol over TCP; it only ever sees encrypted data.
- Windows and Linux (WinAPI and POSIX behind one small platform layer), CI with ThreadSanitizer.

## Design
- Repository format: [docs/FORMAT.md](docs/FORMAT.md)
- Network protocol: [docs/PROTOCOL.md](docs/PROTOCOL.md)
- Decisions and trade-offs: [docs/DECISIONS.md](docs/DECISIONS.md)

## Build
Requirements: CMake 3.25+, a C++17 compiler (Visual Studio 2022 / GCC / Clang), Go 1.23+ for `vaultd`.
Dependencies (zstd, Monocypher, GoogleTest) are downloaded at configure time.

```sh
# Windows
cmake --preset vs2022
cmake --build --preset debug
ctest --preset debug

# Linux
cmake --preset linux && cmake --build --preset linux && ctest --preset linux

# Server
cd vaultd && go run . -listen :7070 -repo ./vault
```

## Usage (planned)
```sh
chunkvault init    ./repo
chunkvault backup  ./repo ~/Documents --threads 8
chunkvault list    ./repo
chunkvault restore ./repo <snapshot-id> ./restored
chunkvault verify  ./repo
chunkvault backup  --remote localhost:7070 ~/Documents
```

## Benchmarks
To do (day 7): throughput vs number of threads, compression level and chunk size.

## License
MIT
