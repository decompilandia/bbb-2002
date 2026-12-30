# BBBSOUND.DAT `[SOUND]` region analysis

## Location
- File: `Big Brother Brasil/Setup.dat`
- Region/tag start: `0x204e0da` (tag `[SOUND]`)
- Preceding tag-length field: `0x00000001`
- Tag size/padding: 32 bytes (`[SOUND]` + NUL padding)
- Payload-length field: `0x00000028` = 40 bytes

## Format
Record follows the same length-prefixed, 32-byte-aligned tag layout used elsewhere in `Setup.dat`:

```
uint32 tag_length      // 1
char   tag[32]         // "[SOUND]"
uint32 payload_length  // 0x28 = 40
byte   payload[40]
```

## Directory / payload contents
The 40-byte payload at `0x204e0da + 36` is entirely zero:

```
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00
```

Interpreting the first 32-bit field as the directory entry count gives `0`.

## Effect count
- **0 effects** in this `[SOUND]` directory payload.

## Notes
- This `[SOUND]` tag appears to be an empty/null sound directory entry: valid tag and payload-size fields, but no directory entries or effect records follow in its 40-byte payload.
- If a populated BBBSOUND directory exists elsewhere, it is not represented by the payload at `0x204e0da`.