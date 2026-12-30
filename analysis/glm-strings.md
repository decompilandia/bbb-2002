# STRINGS Section Extraction Report

## Summary
Successfully parsed and dumped the STRINGS section from `extracted/BBB.DAT` to `extracted/strings.txt`.

## Format Analysis

Per `analysis/strctrl-code.md`, the StrCtrl loader format is:
- Header: 3 × uint32 (`count`, `slots`, `data_size`)
- Index: `count` × 12-byte records (`id`, `offset`, `length`)
- Blob: `data_size` bytes of raw text

## STRINGS Section Header

| Field | Value |
|---|---|
| Offset | `0x16d6399` |
| count | **313** |
| slots | **500** (max ID + 1) |
| data_size | **6071** bytes |

## Index Record Layout

Each 12-byte record: `(uint32 id, uint32 offset, uint32 length)`

Sample records:
```
Record 0: id=0, offset=0, length=15
Record 1: id=1, offset=15, length=9
Record 2: id=2, offset=24, length=16
...
```

## Blob Location

- Blob starts at: `0x16d6399 + 12 + (313 * 12) = 0x16d76c5`
- Size: 6071 bytes
- Encoding: **CP1252/Latin-1** (Portuguese text with accented chars)

## Output File

- Path: `extracted/strings.txt`
- Lines: **313 strings**
- Format: `{id}: {text}\x00`

## 30-String Sample

```
0: Menu Principal
1: Créditos
2: Menu de Escolha
3: Selecione um participante
4: Nome:
5: Idade:
6: anos
7: Profissão:
8: Carisma
9: Humor
10: Comunicativo
11: Caráter
12: Preparo Físico
13: Libido
14: Higiene
15: Emocional
16: © 2002 Endemol Entertainment International B.V. sob licença TV Globo Ltda.
20: Jogar
21: Continuar Jogo
22: Ajuda
23: Créditos
24: Sair do Jogo
25: Voltar
26: Aceitar
27: Voltar
30: Prova do Líder
31: Abrir Envelope
32: Clique no Envelope para saber quem será o Líder
33: O Líder desta semana é:
34: Aguarde os participantes
```

## Content Categories

- **IDs 0-27**: Main menu, navigation, participant selection
- **IDs 30-73**: Voting phases (Leader, Group, Public), eliminations
- **IDs 80-88**: Selection prompts (profile, ball, card, dice, etc.)
- **IDs 90-101**: Personality traits (Feliz, Mau-Humorado, Triste, etc.)
- **IDs 102-197**: Game items (colored balls, chess pieces, cards, dice, balloons, treasure chests, seashells)
- **IDs 198-223**: Leader challenge results, victory/elimination messages
- **IDs 300-372**: Day names, pause/help, keyboard shortcuts
- **IDs 375-416**: Action labels (Conversar, Elogiar, Varrer, Cozinhar, etc.)
- **IDs 450-470**: Status displays, relationship info, activity states

## Notes

- Non-contiguous IDs (gaps at 17-19, 28-29, etc.) — `slots=500` covers sparse ID space
- All strings are null-terminated
- Printf-style format strings present (`%s`, `%d`, `%02d:%02d`)
- Portguese language confirms BBB (Big Brother Brasil) game origin