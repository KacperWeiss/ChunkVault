# Plan: one week, Sat 12.12 – Fri 18.12.2026

Goal: a working, tested, benchmarked backup engine that I can explain line by line in a technical interview.
Each day ends with a green build, green tests and a commit. If a day slips, cut from "Stretch", never from tests.

Legend: **[core]** = write it yourself, Claude only reviews and explains. **[assist]** = Claude may draft, you review.

## Day 0 (before Fri 11.12, optional)
- [ ] Install Go (`winget install GoLang.Go`), do the first part of the Go tour (basics, goroutines, channels).
- [ ] Read docs/FORMAT.md and docs/PROTOCOL.md, change anything you disagree with (log it in DECISIONS.md).

## Day 1 (Sat): repository + single-threaded backup/restore
- [ ] **[core]** `Repository::init/open`: creates the layout from FORMAT.md, writes and validates `config`.
- [ ] **[core]** Fixed-size chunker over a file stream (`ChunkReader`): yields chunks of `chunk_size`, last one shorter.
- [ ] **[core]** Chunk id = BLAKE2b-256 (hex). Store chunk object if it doesn't exist yet (= dedup).
- [ ] **[core]** Snapshot manifest: write, read, list.
- [ ] CLI: `init`, `backup`, `restore`, `list`.
- Tests: empty file, file smaller / equal / larger than a chunk, nested directories, restore gives identical bytes,
  backing up the same data twice adds no new chunks.

## Day 2 (Sun): compression + encryption
- [ ] **[core]** `compress()` / `decompress()` with zstd (level in config), store raw if compression doesn't help.
- [ ] **[core]** Password → key with Argon2 (salt + params in config), key check value so a wrong password fails fast.
- [ ] **[core]** Seal chunk objects with XChaCha20-Poly1305 (random 24-byte nonce per object, header as additional data).
- [ ] **[core]** Keyed chunk ids (BLAKE2b with a key derived from the master key), so ids don't reveal content.
- Tests: round trip, wrong password, flipped byte in a chunk → authentication error, incompressible data.

## Day 3 (Mon): multithreaded pipeline
- [ ] **[core]** `BoundedQueue<T>` (mutex + two condition variables, `close()`), unit tests incl. many producers/consumers.
- [ ] **[core]** Pipeline: 1 reader → N workers (hash, dedup check, compress, encrypt) → 1 writer; backpressure via
      bounded queues; first error cancels everything and is reported.
- [ ] `--threads N` option; deterministic result regardless of N (same snapshot, same chunk set).
- [ ] **[assist]** `bench` command: generate test data (compressible / random), print MB/s.
- Tests: N = 1, 2, 8 give identical snapshots; an error in a worker stops the pipeline without hanging.

## Day 4 (Tue): fault tolerance + platform layer
- [ ] **[core]** `atomic_write(path, bytes)`: temp file → flush to disk → rename. POSIX: `open/write/fsync/rename` (+ fsync of
      the directory). Windows: `CreateFileW/WriteFile/FlushFileBuffers/MoveFileExW(MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)`.
- [ ] Snapshot written last: an interrupted backup leaves only orphan chunks, never a broken snapshot.
- [ ] **[core]** `verify`: re-reads every chunk, checks MAC and hash, reports missing/corrupted chunks and affected files.
- [ ] Re-running an interrupted backup reuses already stored chunks (resume for free thanks to dedup).
- Tests: corrupt a chunk → verify finds it; simulate a crash between chunks and snapshot.

## Day 5 (Wed): vaultd in Go
- [ ] **[core]** TCP server: framing from PROTOCOL.md, one goroutine per connection, `HELLO`, `HAS`, `PUT`, `COMMIT`.
- [ ] Stores the encrypted blobs as-is (server never sees the key), atomic writes, chunk existence check.
- [ ] Timeouts (`SetReadDeadline`), max frame size, graceful shutdown on Ctrl+C (`context`, `sync.WaitGroup`).
- Tests: `go test` with an in-process server (`net.Pipe` or a listener on :0), malformed / oversized frames.

## Day 6 (Thu): C++ network client
- [ ] **[core]** Socket wrapper with RAII: Winsock (`WSAStartup`, `SOCKET`) and POSIX (`int fd`) behind one interface.
- [ ] `backup --remote host:port`: `HAS` in batches (only send missing chunks), `PUT`, `COMMIT`; retry on reconnect.
- [ ] Capture a backup session in **Wireshark** (filter `tcp.port == 7070`), screenshot into docs/.
- Tests: client against a fake server in a thread (loopback).

## Day 7 (Fri): polish
- [ ] Benchmarks in README: MB/s vs threads (1, 2, 4, 8), zstd level, chunk size; where is the bottleneck (CPU vs disk)?
- [ ] CI green on Windows + Linux, ThreadSanitizer job green.
- [ ] README: design, trade-offs, what I'd do next. DECISIONS.md complete.
- [ ] Prepare 5 talking points for the interview (see bottom).

## Stretch (only if ahead)
- Content-defined chunking (FastCDC / rolling hash) to survive inserts in the middle of files.
- Pack files instead of one file per chunk (fewer small files).
- S3-compatible backend in vaultd (MinIO in Docker).
- Restore in parallel.

## Interview talking points
1. Why chunk + dedup by hash; fixed vs content-defined chunking.
2. Compress before encrypt; nonce handling; why AEAD; keyed ids.
3. Pipeline design: bounded queues, backpressure, cancellation, where the bottleneck is (numbers!).
4. Crash consistency: write order, atomic rename, fsync, verify.
5. Go vs C++: goroutines + channels vs threads + condition variables; what was easier/harder.
