# Repository format (draft, version 1)

Change freely during day 1; record changes in DECISIONS.md. All integers are little-endian.

## Layout
```
<repo>/
  config              repository settings (text, key=value), written once by `init`
  chunks/ab/abcd...   one file per chunk object, sharded by the first 2 hex chars of the id
  snapshots/<id>      one sealed manifest per snapshot (id = UTC timestamp + random suffix)
  tmp/                temp files for atomic writes; safe to delete when no backup runs
```

## config
```
format_version=1
chunk_size=4194304
compression=zstd
compression_level=3
kdf=argon2id
kdf_salt=<hex, 16 bytes>
kdf_memory_kib=65536
kdf_passes=3
key_check=<hex: AEAD-sealed known value, proves the password is right>
```

## Chunk object
| Offset | Size | Field |
|---|---|---|
| 0 | 4 | magic `CVCK` |
| 4 | 1 | format version (1) |
| 5 | 1 | flags: bit 0 = zstd-compressed (else raw) |
| 6 | 2 | reserved (0) |
| 8 | 24 | nonce (random) |
| 32 | n | ciphertext of the (compressed) chunk |
| 32+n | 16 | Poly1305 MAC |

Bytes 0–31 are authenticated as additional data, so flags can't be flipped unnoticed.
Chunk id = keyed BLAKE2b-256 of the **plaintext, uncompressed** chunk (so dedup works across compression settings).

## Snapshot manifest (plaintext before sealing, then stored like a chunk object with magic `CVSN`)
```
snapshot <id> <utc-time> <source-path>
file <size> <relative-path>
chunk <id>
chunk <id>
dir <relative-path>
...
end <file-count> <total-bytes>
```
Paths: UTF-8, `/` separators, relative to the source root; reject `..` and absolute paths on restore.
