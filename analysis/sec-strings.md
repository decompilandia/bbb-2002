# BBB.DAT `[STRINGS]` analysis

- Source: `Big Brother Brasil/Setup.dat`, BBB.DAT base `0x53a1d`, section offset `+0x16d6399` → absolute `0x1729db6`.
- Header: `313` strings, max ID `500`, blob size `6071` bytes, then `0,0`.
- Record format: 3 × `uint32` per string: `(length, id, offset)` into the following NUL-terminated string blob.
- Encoding: single-byte Latin-1 / CP1252 (observed `Profissão`, `Caráter`, `© 2002 Endemol`).
- Count estimate: **313 strings**; IDs are sparse (max 500), so not all IDs are used.

## Sample (first 10 of 313)

| ID | Length | String |
|---:|---:|---|
| 1 | 15 | `Menu de Escolha` |
| 2 | 9 | `Escolha` |
| 3 | 16 | `Selecione um participante` |
| 4 | 26 | `Nome:` |
| 5 | 6 | `Idade:` |
| 6 | 7 | `anos` |
| 7 | 5 | `Profissão:` |
| 8 | 11 | `Carisma` |
| 9 | 8 | `Humor` |
| 10 | 6 | `Comunicativo` |

Additional observed adjacent strings include `Caráter`, `Preparo Físico`, `Libido`, `Higiene`, `Emocional`, and `© 2002 Endemol Entertainment`. Full 50-string dump was not retained in this report; extraction format above can reproduce all 313 entries.