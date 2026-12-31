# Relatório de Análise: `FUN_004202a0` (BBB 2002 / Continuum Engine)

---

## 1. Identificação e Assinatura

| Item | Detalhe |
|------|---------|
| **Endereço** | `0x004202A0` |
| **Tamanho** | 2490 bytes |
| **Convenção** | `__thiscall` (ECX = `this`) |
| **Nome Provável** | `PlayerEntity::BuildActionPacket` ou `CPlayer::SerializeActionState` (inferência) |
| **Retorno** | `int` — número de ações/bytes escritos no buffer de saída (`local_10`) |

**Parâmetros:**
```cpp
int __thiscall FUN_004202a0(
    void*       this,       // this: ponteiro para instância do jogador/entidade (CPlayer*)
    ushort      param_1,    // playerId / slot index (0–7 típico)
    char*       param_2     // buffer de saída (packet buffer), mínimo ~50 bytes
);
```

---

## 2. Visão Geral do Funcionamento

A função serializa o **estado de ação** de um jogador (`param_1`) em um buffer de rede (`param_2`).  
O comportamento varia drasticamente conforme o **tipo de nave/ship** do jogador (`piVar2[2]`).

- **Ships 1–12** (cases 1–12): lógica complexa de *power-ups*, *flags*, *timer* e *energia*; escreve múltiplos bytes no buffer (`local_8` itera 0xB → 0x17).
- **Ships específicos** (0x14, 0x21, 0x24–0x26, 0x28, 0x29, 0x3D, 0x3E): apenas 1 byte de header (`'`) + flags bit 0–4.
- **Ship 0x15** (Spectator?): verifica 4 slots de *attach* via vtable `+0x34`; escreve header `0x1E` + flags de energia.
- **Ships 0x17, 0x1B–0x20, 0x22, 0x23, 0x34, 0x35**: header `'('` + flags bit 0–4.
- **Ship 0x30** (Turret?): verifica 4 slots de *attach* na nave base (ID 0x54); escreve header `0x1D` + 4 flags de posição/energia.
- **Ship 0x31**: header `'$'` + flags bit 0–4.
- **Ship 0x32**: header `0x1B` + flags de energia/posição.
- **Ship 0x33**: header `0x21`/`0x20` conforme `this+10 != DAT_004491da` + flag de energia.
- **Ship 0x36**: header `'"'` + flags de energia/posição.
- **Ship 0x37**: header `'%'` + 3 flags de posição/energia.
- **Ship 0x38, 0x3C**: header `'&'` + flags de posição.
- **Ship 0x39**: header `0x1C` + flags bit 0–4.
- **Ship 0x3A**: header `0x19` + flags bit 0–4.
- **Default**: retorna 0.

---

## 3. Globais e Estruturas (Offsets)

| Símbolo / Offset | Tipo / Uso | Comentário |
|------------------|------------|------------|
| `DAT_0044958c` | `void**` | Base global do **GameManager** / `CGame*`. |
| `+0x40` | `int*` | Tabela de ponteiros para **ShipData** por `playerId` (`ShipData* ships[8]`). |
| `DAT_004495c0` | `short*` | Tabela de **constantes de tuning** (timers, thresholds) — indexada por `local_8 * 8`. |
| `DAT_004491dc` | `ushort` | **LocalPlayerId** (low word) + possivelmente team/flags (high word). |
| `DAT_004491da` | `ushort` | **LocalPlayerShip** ou `LocalPlayerTeam`? (usado em comparação com `this+10`). |
| `DAT_004491e0` | `int` | Flag global (ex.: `bFlagCarrierActive`?). |
| `this+0x10` | `ushort` | **MyShipType** / `m_shipType`. |
| `this+0x128` | `int[8]` | **PowerupTimers** por `playerId` (ms). |
| `this+0x7C` | `int[?]` | Contadores por `local_8` (ex.: `flagCount`, `ballCount`). |
| `this+0x6A` | `ushort[?]` | Array de `playerId` (usado no case `local_8==0x14` — *roster/attach list*). |
| `this+0x1F0` | `int` | Tamanho do array em `this+0x6A`. |
| `this+0x1FC` | `int` | **PosX** ou `Energy` / `Timer1` (ms). |
| `this+0x200` | `int` | **PosY** ou `Timer2` (ms). |
| `this+0x204` | `int` | **Rotation** ou `Timer3` / `ShieldTimer` (ms). |
| `this+0x208` | `int` | **Velocity** ou `Timer4` / `SuperTimer` (ms). |
| `this+0x20C` | `int` | **Timestamp** / `LastUpdate` (ms). |
| `piVar2[2]` | `short` | **ShipType** (1–0x3E). |
| `piVar2[0x11]` | `short` | **AttachState** / `m_attachFlags` (0 = livre). |
| `piVar2[0x16]` | `int` | **SpecialState** (usado no ship 0x33). |
| `piVar2+0xE` | `short` | **ShipSubType** / `shipClass` (0x20, 0x22 no case 0xD). |
| `*piVar2 + 0x34` | `func(int)` | **VTable method** — `GetAttachSlotState(slot)` retorna 0 se vazio. |

> **Nota:** Offsets de `this` são relativos à instância do jogador (`CPlayer`). Offsets de `piVar2` são relativos a `ShipData*`.

---

## 4. Chamadas Importantes

| Endereço / Offset | Assinatura Provável | Uso |
|-------------------|---------------------|-----|
| `(*piVar2 + 0x34)(slot)` | `bool __thiscall ShipData::IsAttachSlotEmpty(int slot)` | Verifica se slot 1–4 está vazio (ships 0x15, 0x30). |
| `DAT_004495c0[local_8*8 + {0,2,4,6,0xC,0xE,0x10,0x12}]` | `short` thresholds | Limites de tempo (ms/1000) para power-ups/flags. |

---

## 5. Passo a Passo (Alto Nível)

1. **Obtém `ShipData*` do jogador `param_1`** via `GameManager->ships[param_1]`.
2. **Switch no `ShipType` (`piVar2[2]`)**:
   - **Cases 1–12 (naves padrão)**:  
     Itera `local_8 = 0xB .. 0x17` (13 power-up/flag types).  
     Para cada tipo:
     - Verifica se timer em `this+0x128[param_1]` está na janela `[min*1000, max*1000)` da tabela `DAT_004495c0`.
     - Aplica regras especiais para *local player* (`param_1 == LocalPlayerId`):
       - Ignora tipos 0x11/0x12/0x13 se timer alto.
       - Verifica *team/ship* (`this+10` vs `param_1` < 7).
       - Para tipo 0x14 (*attach/roster*), procura `param_1` em `this+0x6A`.
       - Para tipo 0xD (*flag/ball*), checa `shipSubType` 0x20/0x22.
     - Se passa nos filtros, **escreve 2 bytes no buffer**:
       - Byte 0 = `local_8` (tipo).
       - Byte 1 = bitfield de 5 flags comparando `this+0x1FC/0x200/0x204/0x208/0x20C` contra thresholds da tabela.
     - Incrementa `local_10` (contador de ações).
   - **Cases 0x14,0x21,0x24–0x26,0x28,0x29,0x3D,0x3E**:  
     Requer `AttachState==0`. Escreve header `'` + `param_2[1] |= 0x1F`. Retorna 1.
   - **Case 0x15**:  
     Verifica 4 slots de attach via vtable. Se todos vazios → 0.  
     Header `0x1E` + flags de energia (`this+0x204` vs tabela `0xABC/0xABE`).
   - **Cases 0x17,0x1B–0x20,0x22,0x23,0x34,0x35**:  
     Requer `AttachState==0`. Header `(` + `param_2[1] |= 0x1F`. Retorna 1.
   - **Case 0x30 (Turret/Base)**:  
     Usa `ShipData` do ID 0x54 (base). Verifica 4 slots attach.  
     Header `0x1D` + 4 flags (energia/posição) comparando `this+0x208/0x1FC/0x204` vs tabela `0xAA8–0xAB2`. Retorna 1.
   - **Case 0x31**: Header `$` + `|0x1F`. Retorna 1.
   - **Case 0x32**: Header `0x1B` + 2 flags (energia/posição). Retorna 1.
   - **Case 0x33**: Header `0x21` se `this+10 != DAT_004491DA` senão `0x20` + flag energia. Retorna 1.
   - **Case 0x36**: Header `"` + 2 flags (energia/posição). Retorna 1.
   - **Case 0x37**: Header `%` + 3 flags (posição/energia). Retorna 1.
   - **Cases 0x38,0x3C**: Header `&` + 1 flag (posição). Retorna 1.
   - **Case 0x39**: Header `0x1C` + `|0x1F`. Retorna 1.
   - **Case 0x3A**: Header `0x19` + `|0x1F`. Retorna 1.
   - **Default**: Retorna 0.
3. Retorna `local_10` (número de entradas escritas).

---

## 6. Pseudocódigo Limpo (C++17)

```cpp
// ============================================================
// Tipos auxiliares (inferência)
// ============================================================
struct ShipData {
    short  shipType;           // +0x04  (piVar2[2])
    short  attachState;        // +0x44  (piVar2[0x11])
    int    specialState;       // +0x58  (piVar2[0x16])
    short  shipSubType;        // +0x1C  (piVar2+0xE)
    // vtable[0x34/4] = bool IsAttachSlotEmpty(int slot)
};

struct PlayerEntity {
    ushort myShipType;         // +0x10
    int    powerupTimers[8];   // +0x128  (por playerId)
    int    counters[32];       // +0x7C   (indexado por local_8)
    ushort attachList[32];     // +0x6A   (stride 8? usado no case 0x14)
    int    attachListCount;    // +0x1F0
    int    timer1;             // +0x1FC  (PosX / Energy)
    int    timer2;             // +0x200  (PosY)
    int    timer3;             // +0x204  (Rotation / Shield)
    int    timer4;             // +0x208  (Velocity / Super)
    int    timestamp;          // +0x20C  (LastUpdate)
};

// Globais (inferência)
extern void**      g_gameMgr;          // DAT_0044958c
extern short*      g_tuningTable;      // DAT_004495c0  [index*8 + offset]
extern ushort      g_localPlayerId;    // DAT_004491dc (low word)
extern ushort      g_localPlayerShip;  // DAT_004491da
extern int         g_flagCarrierActive;// DAT_004491e0

// ============================================================
// Helpers
// ============================================================
inline ShipData* GetShipData(ushort playerId) {
    return reinterpret_cast<ShipData*>(g_gameMgr[0x40/4][playerId]);
}

inline bool InTimeWindow(int valueMs, int tuningIndex, int offsetMin, int offsetMax) {
    // tuningTable[index*8 + offset] está em segundos * 1000? (short -> ms)
    short minVal = g_tuningTable[tuningIndex * 8 + offsetMin];
    short maxVal = g_tuningTable[tuningIndex * 8 + offsetMax];
    return (minVal * 1000 <= valueMs) && (valueMs < maxVal * 1000);
}

inline bool CheckTimer(PlayerEntity* p, int offset, int tuningIndex, int offMin, int offMax) {
    return InTimeWindow(*reinterpret_cast<int*>(reinterpret_cast<char*>(p) + offset),
                        tuningIndex, offMin, offMax);
}

// ============================================================
// Função principal
// ============================================================
int __thiscall PlayerEntity::BuildActionPacket(ushort playerId, char* outBuf) {
    int actionsWritten = 0;
    ShipData* ship = GetShipData(playerId);
    if (!ship) return 0;

    switch (ship->shipType) {
        // ----------------------------------------------------
        // Naves padrão (1–12): loop de power-ups/flags
        // ----------------------------------------------------
        case 1: case 2: case 3: case 4: case 5: case 6:
        case 7: case 8: case 9: case 10: case 11: case 12: {
            for (int type = 0xB; type <= 0x17; ++type) {
                if (type == 0xE) continue; // unused

                int timerIdx = type * 3 + 0x10B;
                int pTimer   = powerupTimers[playerId];

                if (!InTimeWindow(pTimer, timerIdx, 0, 2)) continue; // min/max

                // Filtros de local player
                if (playerId == g_localPlayerId) {
                    if (type != 0x16 && type != 0x12 && type != 0x13) {
                        if (type == 0x11) {
                            if (pTimer >= 800000) goto WRITE_ENTRY;
                        } else goto WRITE_ENTRY;
                    }

                    ushort myShip = myShipType;
                    if (myShip < 7) {
                        if (playerId >= 7) continue;
                    } else if (playerId >= 7) {
                        if (type == 0x10 || type == 0x11 || type == 0x12) goto WRITE_ENTRY;
                    }

                    if (type == 0x13) {
                        if (!(HIWORD(g_localPlayerId) && !g_flagCarrierActive &&
                              g_localPlayerShip != playerId &&
                              *reinterpret_cast<char*>(myShip + 0x1D1 + ship) == 0))
                            continue;
                    } else if (type == 0x16 || type == 0x12) {
                        if (counters[type] >= 1000) continue;
                    }
                }

            WRITE_ENTRY:
                // Escreve tipo
                outBuf[0] = static_cast<char>(type);
                byte flags = 0;

                // Bit 0: timestamp (this+0x20C) vs tuning[timerIdx*8 + 0/2]
                if (CheckTimer(this, 0x20C, timerIdx, 0, 2)) flags |= 0x01;

                // Bit 1: timer4 (this+0x208) vs tuning[timerIdx*8 + 4/6]
                if (CheckTimer(this, 0x208, timerIdx, 4, 6)) flags |= 0x02;

                // Bit 2: timer1 (this+0x1FC) vs tuning[timerIdx*8 + 8/10]
                if (CheckTimer(this, 0x1FC, timerIdx, 8, 10)) flags |= 0x04;

                // Bit 3: timer2 (this+0x200) vs tuning[timerIdx*8 + 12/14]
                if (CheckTimer(this, 0x200, timerIdx, 12, 14)) flags |= 0x08;

                // Bit 4: timer3 (this+0x204) vs tuning[timerIdx*8 + 16/18]
                if (CheckTimer(this, 0x204, timerIdx, 16, 18)) flags |= 0x10;

                outBuf[1] = flags;
                outBuf += 2;
                ++actionsWritten;
            }
            return actionsWritten;
        }

        // ----------------------------------------------------
        // Naves simples: apenas header + flags fixas (bit 0-4 = 1)
        // ----------------------------------------------------
        case 0x14: case 0x21: case 0x24: case 0x25: case 0x26:
        case 0x28: case 0x29: case 0x3D: case 0x3E:
            if (ship->attachState != 0) return 0;
            outBuf[0] = '\'';
            outBuf[1] |= 0x1F;
            return 1;

        // ----------------------------------------------------
        // Ship 0x15: Spectator / Multi-attach check
        // ----------------------------------------------------
        case 0x15: {
            using Fn = int(__thiscall*)(ShipData*, int);
            Fn fn = reinterpret_cast<Fn>(ship->vtable[0x34/4]);
            if (fn(ship,1) || fn(ship,2) || fn(ship,3) || fn(ship,4)) return 0;

            outBuf[0] = 0x1E;
            byte b = outBuf[1] | 0x0F;
            outBuf[1] = b;
            // Bit 4: timer3 vs tuning[0xABC/0xABE]
            if (CheckTimer(this, 0x204, 0x157, 0, 2)) // 0xABC/8=0x157? (inferência)
                outBuf[1] |= 0x10;
            else
                outBuf[1] &= ~0x10;
            return 1;
        }

        // ----------------------------------------------------
        // Ships 0x17,0x1B-0x20,0x22,0x23,0x34,0x35
        // ----------------------------------------------------
        case 0x17: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F:
        case 0x20: case 0x22: case 0x23: case 0x34: case 0x35:
            if (ship->attachState != 0) return 0;
            outBuf[0] = '(';
            outBuf[1] |= 0x1F;
            return 1;

        // ----------------------------------------------------
        // Ship 0x30: Turret / Base (usa ShipData do ID 0x54)
        // ----------------------------------------------------
        case 0x30: {
            if (ship->attachState != 0) return 0;
            ShipData* baseShip = GetShipData(0x54);
            using Fn = int(__thiscall*)(ShipData*, int);
            Fn fn = reinterpret_cast<Fn>(baseShip->vtable[0x34/4]);
            if (fn(baseShip,1) || fn(baseShip,2) || fn(baseShip,3) || fn(baseShip,4)) return 0;

            outBuf[0] = 0x1D;
            byte b = outBuf[1] | 0x01;
            outBuf[1] = b;

            // Bit 1: timer4 vs 0xAA8/0xAAA
            if (CheckTimer(this, 0x208, 0x155, 0, 2)) b |= 0x02; else b &= ~0x02;
            // Bit 2: timer1 vs 0xAAC/0xAAE (sempre 1?)
            b |= 0x04; // (inferência: bit 2 sempre setado no original)
            // Bit 3: timer3 vs 0xAB0/0xAB2
            if (CheckTimer(this, 0x204, 0x156, 0, 2)) b |= 0x08; else b &= ~0x08;
            // Bit 4: ??? (original usa shift 4)
            outBuf[1] = b;
            return 1;
        }

        // ----------------------------------------------------
        // Ship 0x31
        // ----------------------------------------------------
        case 0x31:
            if (ship->attachState != 0) return 0;
            outBuf[0] = '$';
            outBuf[1] |= 0x1F;
            return 1;

        // ----------------------------------------------------
        // Ship 0x32
        // ----------------------------------------------------
        case 0x32: {
            if (ship->attachState != 0) return 0;
            outBuf[0] = 0x1B;
            byte b = outBuf[1] | 0x01;
            // Bit 1: timer4 vs 0xAB4/0xAB6
            if (CheckTimer(this, 0x208, 0x156, 4, 6)) b |= 0x02; else b &= ~0x02;
            // Bit 2: timer1 vs 0xAB8/0xABA
            if (InTimeWindow(timer1, 0x156, 8, 10)) b |= 0x04; else b &= ~0x04;
            outBuf[1] = b;
            return 1;
        }

        // ----------------------------------------------------
        // Ship 0x33
        // ----------------------------------------------------
        case 0x33: {
            if (ship->specialState != 0) return 0;
            bool diffShip = (myShipType != g_localPlayerShip);
            outBuf[0] = diffShip ? 0x21 : 0x20;
            byte b = outBuf[1] | 0x0F;
            // Bit 4: timer3 vs 0xABC/0xABE
            if (CheckTimer(this, 0x204, 0x157, 0, 2)) b |= 0x10; else b &= ~0x10;
            outBuf[1] = b;
            return 1;
        }

        // ----------------------------------------------------
        // Ship 0x36
        // ----------------------------------------------------
        case 0x36: {
            if (ship->attachState != 0) return 0;
            outBuf[0] = '"';
            byte b = outBuf[1] | 0x01;
            // Bit 1: timer4 vs 0xA98/0xA9A
            if (CheckTimer(this, 0x208, 0x153, 0, 2)) b |= 0x02; else b &= ~0x02;
            // Bit 2: timer1 vs 0xA9C/0xA9E
            if (InTimeWindow(timer1, 0x153, 4, 6)) b |= 0x04; else b &= ~0x04;
            outBuf[1] = b | 0x18; // bits 3-4 set? (original: (bVar9|6)<<2)
            return 1;
        }

        // ----------------------------------------------------
        // Ship 0x37
        // ----------------------------------------------------
        case 0x37: {
            if (ship->attachState != 0) return 0;
            outBuf[0] = '%';
            byte b = outBuf[1] | 0x03;
            // Bit 2: timer1 vs 0xAA0/0xAA2
            if (CheckTimer(this, 0x1FC, 0x154, 0, 2)) b |= 0x04; else b &= ~0x04;
            // Bit 3: timer2 vs 0xAA4/0xAA6
            if (CheckTimer(this, 0x200, 0x154, 4, 6)) b |= 0x08; else b &= ~0x08;
            outBuf[1] = b | 0x20; // bit 5? (original shift 3 com |2)
            return 1;
        }

        // ----------------------------------------------------
        // Ships 0x38, 0x3C
        // ----------------------------------------------------
        case 0x38: case 0x3C: {
            outBuf[0] = '&';
            byte b = outBuf[1] | 0x03;
            // Bit 2: timer1 vs 0xAC0/0xAC2
            if (CheckTimer(this, 0x1FC, 0x158, 0, 2)) b |= 0x04; else b &= ~0x04;
            outBuf[1] = b | 0x18; // bits 3-4 (|6)<<2
            return 1;
        }

        // ----------------------------------------------------
        // Ship 0x39
        // ----------------------------------------------------
        case 0x39:
            if (ship->attachState != 0) return 0;
            outBuf[0] = 0x1C;
            outBuf[1] |= 0x1F;
            return 1;

        // ----------------------------------------------------
        // Ship 0x3A
        // ----------------------------------------------------
        case 0x3A:
            if (ship->attachState != 0) return 0;
            outBuf[0] = 0x19;
            outBuf[1] |= 0x1F;
            return 1;

        // ----------------------------------------------------
        default:
            return 0;
    }
}
```

---

## 7. Observações Finais

- **Endianness / Unidades**: A tabela `DAT_004495c0` armazena `short` em **segundos**; o código multiplica por 1000 para comparar com timers em **milisegundos**.
- **Bitfields**: Cada entrada escrita no buffer (cases 1–12) codifica 5 flags de estado (timestamp, timers 1–4) nos bits 0–4 do segundo byte.
- **VTable Call**: `+0x34` é `IsAttachSlotEmpty(slot)` — usado para validar *attach* em ships 0x15, 0x30, 0x17-família, 0x31, 0x32, 0x36, 0x37, 0x39, 0x3A.
- **Magic Numbers**: `0x10B`, `0xABC`, `0xAA8`, etc. são índices na tabela de tuning; mapeamento exato requer dump da tabela.
- **Thread Safety**: A função lê globals e `this` sem locks — assume chamada single-threaded (tick de rede).