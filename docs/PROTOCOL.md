# vaultd network protocol (draft, version 1)

TCP, default port 7070. Every message is a frame:

| Size | Field |
|---|---|
| 4 | payload length `n` (little-endian u32, max 8 MiB + 64) |
| 1 | message type |
| n | payload |

The server stores what it receives as-is: chunk objects and snapshots arrive already encrypted,
so vaultd never sees the key or the data.

| Type | Name | Direction | Payload | Reply |
|---|---|---|---|---|
| 0x01 | HELLO | C→S | u16 protocol version, repo name (UTF-8) | HELLO_OK or ERROR |
| 0x02 | HELLO_OK | S→C | u16 protocol version | |
| 0x10 | HAS | C→S | u32 count, count × 32-byte ids | HAVE |
| 0x11 | HAVE | S→C | bitmap, 1 bit per id asked (1 = already stored) | |
| 0x20 | PUT | C→S | 32-byte id, chunk object bytes | ACK or ERROR |
| 0x21 | ACK | S→C | 32-byte id | |
| 0x30 | COMMIT | C→S | snapshot id (UTF-8, u16 length), sealed manifest bytes | ACK or ERROR |
| 0x7F | ERROR | S→C | u16 code, message (UTF-8) | connection may close |

Rules:
- The client batches `HAS` (e.g. 256 ids) and only `PUT`s what's missing.
- `COMMIT` is accepted only after every chunk the snapshot references was stored (server checks).
- Server limits: max frame size, read deadline per frame, max concurrent connections.
- Unknown type or oversized frame → ERROR + close.
