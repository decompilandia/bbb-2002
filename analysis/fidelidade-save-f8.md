# Frente 8 — Save/Load fiel ao decomp

## Evidências no original

- Magic `0xABC00DEF`, path `%s\Savegame.sav` e magic em `buf+0x100`:
  `decomp/clean/clean-18.c:62-69` (`BBB_MakeSavegameFilename @ 004216f0`),
  validação em `clean-18.c:71-95` (`BBB_ValidateSavegame @ 00421720`).
- Ordem do arquivo: `clean-18.c:99-154` (`BBB_LoadSavegame @ 004217b0`),
  escrita em `clean-18.c:158-276` (`BBB_LoadGameState @ 00421900`):
  magic(4) + global(0x88) + metaA(0x34) + metaB(0x34) + BlockA + BlockB
  + ShortInt + ShortInt + 12 registros de agente.
- `Save_ReadBlockA/WriteBlockA @ 00421bc0/00421c10` (`clean-18.c:278-298`):
  `0x34 + 0x34 + 0x1a + 4 = 0x86 (134)` bytes, sem prefixo de tamanho.
- `Save_ReadBlockB/WriteBlockB @ 00421c60/00421cc0` (`clean-18.c:300-320`):
  `0x80 + 0x34 + 0x34 + 0x34 = 0x11c (284)` bytes, sem prefixo.
- `Save_ReadShortInt/WriteShortInt @ 00421d20/00421d60`
  (`clean-18.c:322-338`): `short @ +0x44` (2 bytes) + `int @ +0x58` (4 bytes)
  = 6 bytes por par; dois pares no arquivo.
- `Save_ReadObject/WriteObject @ 00421da0/00422080` (`clean-19.c:2-92`):
  registro fixo de `64 + 128 + 52*3 + 13*2 + 16 + 4*2 + 23*4 + 2*3 + 3*1 + 4`
  = 503 bytes; loop de 12 agentes em `clean-18.c:141-149` e `252-271`.
- Total fixo: `4 + 136 + 52 + 52 + 134 + 284 + 12 + 12*503 = 6710` bytes.
- Sem campo de versão e sem checksum/CRC no decomp; validação é apenas magic
  (`analysis/SAVEGAME_FORMAT.md`, “No Additional Checksum Found”).
- Little-endian: binário original x86; `src/save_endian.h` grava/lê LE explícito.

## Implementado em `src/save.c` / `src/save.h` / `src/save_endian.h`

- Layout fixo original de 6710 bytes, sem prefixos de tamanho inventados.
- `Save_ReadBlockA/B` e `Save_WriteBlockA/B` com tamanhos fixos 134/284.
- `Save_ReadShortInt/WriteShortInt`: par 2+4 bytes em LE, campos em `+0x44/+0x58`.
- `Save_Save/Load`: magic, global(136), metaA/B(52), BlockA/B, dois shorts,
  12 registros fixos de agente (503 bytes cada), com validação de magic e
  participantes.
- `Save_MakeFilename`: `%s\Savegame.sav` + magic em `+0x100`.
- Blocos opacos `meta A/B`, `BlockA/B` e shorts preservados byte-a-byte
  (`Save_SetRaw*/GetRaw*`), sem inventar campos internos.
- Testes selftest: LE16/LE32, MakeFilename/magic, rejeição de arquivo
  inexistente/truncado, tamanhos e roundtrip de BlockA/B/ShortInt, offsets
  originais do arquivo e preservação dos blocos opacos.
  Resultado: 129 passed, 0 failed.

## Itens do plano não implementados (sem evidência no original)

- 3.1 versionamento: o formato original não tem campo de versão; não entrou.
- 3.5 múltiplos slots: original usa um único `Savegame.sav` fixo; não entrou.
- 3.6 UI de slots: original não tem seleção de slots; menu “Continuar Jogo”
  (STRINGS 21/332) já existe e continua usando o save único.
- 3.7 CRC32: decomp não tem checksum; não entrou.
- 3.3 structs internas de MetaA/B: sem evidência de layout; mantidos opacos.

## Inferências / extensões deste port (registradas em PARIDADE.md)

- Mapeamento dos campos de `GameState` dentro dos 136 bytes de global state
  (offsets 0..48) e dos campos de `Participant` na área opaca do registro de
  agente (offset 64), pois o significado dos campos originais não está provado.
- Extensão “EXT1” após os 6710 bytes para participantes 13..16 (o original
  tem 12 slots de agente; o port permite até 16).
- Blob `simulation_save` existente continua anexado após a parte fixa.
