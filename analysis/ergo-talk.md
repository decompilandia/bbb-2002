# TALK and TYPES parse report

## Source and loader evidence

All offsets below are relative to `extracted/BBB.DAT`.

| Section | Start | End | Size | Loader evidence |
|---|---:|---:|---:|---|
| `STRINGS` | `0x16d6399` | `0x16d8a08` | `0x266f` / 9,839 bytes | StrCtrl-format text table |
| `TALK` | `0x16da81f` | `0x16da9a7` | `0x188` / 392 bytes | `FUN_004213a0(DAT_004495cc, 0x4490b8, "TALK")` in `decomp/filtered/clean-08.c` |
| `TYPES` | `0x16da9a7` | `0x17215da` | `0x46c33` / 289,843 bytes | `FUN_0042a170(0x4490b8, "TYPES")` in `decomp/clean/clean-04.c` |

`StrCtrl_LoadFromFile` (`0x0042b0c0`) performs no text transformation. It reads `(count, slots, data_size)`, followed by 12-byte `(id, offset, length)` records and a raw text blob. Display text is therefore raw single-byte Latin-1/CP1252 data, not an additional StrCtrl-encoded stream.

## TALK: confirmed container layout

The first 392 bytes divide exactly as follows:

```text
+0x00  u32 header_a = 236 (0xec)
+0x04  u32 count   = 24
+0x08  TalkRecord records[24]    // 24 * 16 = 384 bytes
```

Each record is:

```c
struct TalkRecord {
    uint32_t selector;   // personality/participant/context candidate
    uint32_t reserved0;  // zero in all 24 records
    uint32_t reserved1;  // zero in all 24 records
    uint32_t string_id;  // STRINGS ID
};
```

This layout is confirmed by the exact section size and the zero middle fields. The meaning of `header_a = 236` is not yet established; it should not be treated as the record count.

### Complete TALK dump

`selector` is a neutral field name: it is plausibly a personality/context selector, but its caller-side semantics remain unproved.

| # | Record file offset | Selector | String ID |
|---:|---:|---:|---:|
| 0 | `0x16da827` |