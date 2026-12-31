# Relatório de Análise e Reimplementação: BBB 2002 (Decompilado)

## 1. Visão Geral
O código apresentado representa o **núcleo da simulação (game loop)** de um jogo de gerenciamento/simulação (provavelmente *Big Brother Brasil 2002* ou engine similar). As funções cobrem:
- Gerenciamento de tempo e escala temporal (`SetTimeScale`, `SetDaysPerTick`).
- Ciclo de vida de entidades: atualização visual, marcação de *dirty flags*, serialização (save/load).
- Bomba de eventos/entrada (`Game_InputAndEventPump`): processa mensagens do Windows, input bruto, comandos de debug/cheat e despacha para sistemas de UI/entidades.
- Tick principal (`Game_MainTick`): orquestra leitura de savegame, atualização de estado e escrita.

**Arquitetura inferida**: Loop único (*single-threaded*), estado global em `DAT_*` (ponteiros para managers globais), entidades polimórficas via vtable (offset `+0x24`, `+0x78`), sistema de arquivos customizado (`FUN_00438791` = read, `FUN_004388a8` = close).

---

## 2. Estruturas de Dados Inferidas (inferência)

```cpp
// Global Game State (provavelmente em um singleton GameManager)
struct GameState {
    int32_t  timeScaleActive;      // DAT_00449218 (0=running, 1=paused/reset)
    int32_t  currentTick;          // DAT_004491f8 (low)
    int32_t  currentTickHigh;      // DAT_004491fc (high) -> 64-bit tick counter
    int32_t  daysPerTickNumerator; // DAT_00449210
    int32_t  daysPerTickDenom;     // DAT_00449214
    int32_t  debugFlag;            // DAT_00449220 (toggle cheat)
    // ... pointers to managers
    EntityManager* entityMgr;      // DAT_0044958c
    InputManager*  inputMgr;       // DAT_00449590
    WindowMsgQueue* msgQueue;      // DAT_004495c4
    RawInput*      rawInput;       // DAT_00449594
    UIManager*     uiMgr;          // DAT_004495a4
    SaveBuffer*    saveBuffer;     // DAT_004491c8 (alocado dinamicamente)
};

// Entity Manager (DAT_0044958c)
struct EntityManager {
    uint32_t entityCount;          // offset +0x38
    Entity** entityArray;          // offset +0x40 (array de ponteiros, 1-based index?)
};

// Entity Base (polimórfico via vtable)
struct Entity {
    VTable* vptr;                  // offset 0
    uint16_t typeId;               // offset +0x0A (piVar1+2) -> range 0x50..0xE9
    uint8_t  flags;                // offset +0x12 (bit 2 = 0x04 "dirty/skip visual"?)
    // ...
    // VTable offsets conhecidos:
    // +0x24: UpdateVisual() / TickVisual()
    // +0x78: MarkDirty(int, int, int) / SetDirtyFlags()
};

// Input Event (local_d4 em Game_InputAndEventPump)
struct InputEvent {
    uint8_t  type;        // low byte  (switch cases: 0x21, 0x23, 0x2c, 0x2d, etc)
    uint8_t  subType;     // high byte (cVar6)
    uint8_t  keyCode;     // bStack_d2
    uint8_t  keyState;    // bStack_d1
    int8_t   delta;       // cStack_d0
};

// UI State Serialization (Game_UpdateUI / Game_CheckEndCondition offsets)
struct UIState {
    // offset +0x4f8
    uint8_t  unk1;
    uint8_t  unk2;
    uint16_t unk3;       // +0x4f4
    uint16_t unk4;       // +0x4f6
    uint64_t unk5;       // +0x4fa (6 bytes)
    uint64_t unk6;       // +0x500 (6 bytes)
    // ...
    // Game_CheckEndCondition
    uint8_t  endCond1;   // +0x526
    uint8_t  endCond2;   // +0x524
    uint8_t  endCond3;   // +0x525
    char     padding[0x30]; // +0x4f4 (0x30 bytes)
};
```

---

## 3. Análise Detalhada por Função

### 3.1 `ResetTransientState` (0x00404330)
```c
DAT_00449218 = 1;
```
**Lógica**: Seta flag global `timeScaleActive = 1` (pausado/estado inicial). Chamado na inicialização ou reset de nível.
**Reimplantação**: `GameState::ResetTransient() { isPaused = true; }`

### 3.2 `SetTimeScale` (0x00404340)
```c
DAT_00449218 = 0; // Unpausa
lVar1 = FUN_0042b660(DAT_0044ba00); // QueryPerformanceCounter ou similar (retorna 64-bit)
DAT_004491f8 = (int)lVar1;          // Low
DAT_004491fc = (int)(lVar1 >> 32);  // High
```
**Lógica**: Inicia contagem de tempo real (high-res timer). Zera `timeScaleActive` e captura *timestamp* base.
**Reimplantação**: `GameState::StartClock() { paused=false; baseTick = GetHighResTicks(); }`

### 3.3 `ApplyEntityVisualUpdate` (0x00404370)
Itera `entityArray[1..count-1]` (índice 1-based **inferência**).
**Filtros**:
1. `entity != null`
2. `typeId ∈ [0x50, 0xE9]` (tipos de "participantes/objetos visuais"?)
3. `(flags & 0x04) == 0` (não está "sujo/bloqueado")
4. `(entity->next->flags & 0x1E) != 0` (próximo tem flags de relevância: visível, ativo, etc)
**Ação**: Chama `vptr->UpdateVisual()` (offset `+0x24`).
**Reimplantação**: `EntityManager::UpdateVisuals()` -> `for(e: entities) if(e->ShouldUpdateVisual()) e->UpdateVisual();`

### 3.4 `MarkEntitiesDirty` (0x004043d0)
Mesmo loop de `ApplyEntityVisualUpdate`, mas:
- Condição invertida: `(flags & 0x04) != 0` (está "sujo").
- Chama `vptr->MarkDirty(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF)` (offset `+0x78`).
**Lógica**: Força atualização completa de renderização/estado para entidades marcadas.
**Reimplantação**: `EntityManager::ForceDirtyUpdate()` -> `e->MarkDirty(ALL_DIRTY);`

### 3.5 `SetDaysPerTick` (0x00404430)
```c
DAT_00449210 = (DAT_00449210 * param_1) / DAT_00449214;
DAT_00449214 = param_1;
```
**Lógica**: Ajusta a razão de dias de jogo por tick de simulação. Mantém progresso acumulado (`numerator`) proporcional ao novo denominador.
**Exemplo**: Se `num=10, den=5` (2 dias/tick) -> muda para `param_1=10` -> `num = (10*10)/5 = 20`, `den=10` (ainda 2 dias/tick).
**Reimplantação**: `GameState::SetTimeCompression(int newDenom) { tickAccumulator = (tickAccumulator * newDenom) / daysPerTickDenom; daysPerTickDenom = newDenom; }`

### 3.6 `Game_InputAndEventPump` (0x00404460) — **Coração do Loop**
Estrutura: `do { PumpOSMessages(); PumpRawInput(); ProcessGameInput(); DispatchToUI(); } while(running);`

#### A. Bomba de Mensagens OS (`FUN_00437ea0`, `FUN_0042a510`)
- `FUN_00437ea0(DAT_004495c4, &local_98)`: `PeekMessage`/`GetMessage` wrapper. Retorna 0 para `WM_QUIT`.
- `FUN_0042a510`: `TranslateMessage`/`DispatchMessage` ou despacho interno.

#### B. Input Bruto (`FUN_00437cb0` -> `local_d4`)
Lê fila de input bruto (DirectInput/Raw Input). `local_d4` = `USHORT` pack: `type | (subType << 8)`.

#### C. **Cheats/Comandos de Debug** (Switch `local_d4 & 0xFF`)
| Case | Tipo | Condição | Ação |
|------|------|----------|------|
| `0x21` | Cheat Recursos | `keyCode && keyState` | Seta `resources[4..12] = 1,000,000` (dinheiro/comida?) |
| `0x23` | Time Warp | `subType==2 && keyCode && keyState && !paused` | `currentTick = daysPerTickDenom` (avança 1 "dia" lógico?) |
| `0x2c` | Debug Func | `subType==2` | Chama `FUN_00422590()` (dump estado?) |
| `0x2d` | Toggle Debug Flag | `subType==2 && keyCode && keyState` | `debugFlag ^= 1`; Chama callback em `DAT_00448fb4` com coords do player (`DAT_004495c0`) |

#### D. Empacotamento Evento para UI (`local_c4` struct)
```c
local_c4 = 1;                    // Event count?
local_c1 = (delta<<1 | keyState)<<1 | keyCode; // Packed flags
local_c3 = type; local_c2 = subType;
FUN_0042a7b0(inputMgr, &local_c4); // Push para InputManager
```

#### E. Consumo InputManager (`FUN_0042a9f0` -> `local_68[26]`)
Lê eventos processados para array fixo de 26 `int` (slots de ação/bindings?). Zera se vazio.

#### F. Dispatch para UI Manager (`FUN_0040aa30` -> `uVar4`)
Retorna **código de ação UI**:
- `2`: Ação simples (byte `10` + 2 bytes estado UI) -> `FUN_004238a0(entityMgr, currentEntity, payload, 3)`
- `3`: Ação com `ushort` (byte `0x2A` + `ushort` de UI) -> `FUN_004238a0(..., 3)`
- `4`: **Ações complexas de jogo** (switch `bVar1` = ActionID em `UI+0x3C0`):
  - **Validação de pré-requisitos**: Verifica `UI+0x3C1` (bitmask de requisitos: bits 0,1,2,3,4 = 0x1F).
  - **Payloads variados**:
    - `ActionID ∈ {0xB..0x12, 0x14..0x17, 0x19, 0x1B..0x1E, 0x21, 0x24..0x28}`: Payload 3 bytes (`ActionID`, `ushort`).
    - `0x13`: Payload 5 bytes (`ActionID`, `ushort`, `ushort`).
    - `0x22`: Payload 5 bytes (`ActionID`, `ushort`, `byte`, `byte`).
  - **Fallback**: `FUN_0040ce90(UI)` (cancel/cleanup).

#### G. Condição de Saída
```c
if (osMsgQuit == 0 && inputEmpty == 0) {
    FUN_0040b4c0(uiMgr, &msg); // Processa idle/frame?
    return;
}
```

### 3.7 `Game_UpdateEntities` (0x00404890) — **Load Level/Save**
**Fluxo**:
1. Abre arquivo `TYPES` (provavelmente `types.dat` ou chunk no save) via `FUN_0042a170`.
2. Lê header: `local_c` (count), `local_8` (size buffer).
3. Aloca `saveBuffer` (`DAT_004491c8`) = `local_8 * 2` bytes.
4. Loop `local_c` vezes: Lê `typeId` (`local_4`).
   - `< 1` ou `> 0xE9` ou `== 0xD` -> `FUN_00404e10` / `FUN_00404d30` (entidades especiais/sistema).
   - `[1, 0xC]` -> `FUN_00404bf0` (tipos básicos).
   - `[0x50, 0xE9]` -> `FUN_00404eb0` (entidades complexas/participantes).
5. Lê buffer de dados brutos (`FUN_00438791` -> `saveBuffer`, `2 * local_8` bytes).
6. Fecha arquivo.

**Inferência**: Formato de save **type-tagged**. `saveBuffer` é pool de dados serializados das entidades (ponteiros relativos resolvidos depois em `Game_HandleEvent`).

### 3.8 `Game_GetFlag` (0x004049b0)
Lê 1 byte (flag de versão/tipo de save?) para `param_2`.

### 3.9 `Game_HandleEvent` (0x004049d0) — **Deserialização de Entidade**
Recebe `param_1` (FILE*), `param_2` (ponteiro para struct `EntityRuntime` alocada no tick).
**Offsets lidos sequencialmente** (tamanho total ~0x554 bytes = 1364 bytes):
| Offset | Size | Descrição |
|--------|------|-----------|
| `+0x4EC` | 1 | Flag ativo/count de sub-componentes? |
| `+0x04`  | 0x60 (96) | Array de 6 `uint32_t` (índices/handles). **Resolução de ponteiros**: `*(uint32_t*) = GlobalTable[ index ]` (base `DAT_0044b9fc + 0x1480c + tableIdx*0x144 + handle*0x14`). |
| `+0x64`  | 0x80 (128) | Dados brutos (stats, inventário?). |
| `+0xE4`  | 0x400 (1024) | Buffer grande (IA, histórico, strings?). |
| `+0x4EE` | 1 | Flag. |
| `+0x4EF` | 1 | Flag. |
| `+0x4E8` | 2 | `uint16_t` (HP? Dia atual?). |
| `+0x4EA` | 2 | `uint16_t`. |
| `+0x4F0` | 1 | Flag. |
| `+0x4F1` | 1 | Flag. |
| `+0x4ED` | 1 | Flag. |
| `+0x4E4` | 4 | `uint32_t` **Offset relativo no `saveBuffer`** -> Resolvido: `DAT_004491c8 + value * 2`. |

### 3.10 `Game_UpdateUI` (0x00404b10) — **Serialização UI State (Save)**
Escreve no arquivo (`param_1`) a partir de `param_2` (UI State struct):
| Offset | Size | Notas |
|--------|------|-------|
| `+0x4F8` | 1 | |
| `+0x4F9` | 1 | |
| `+0x4F4` | 2 | |
| `+0x4F6` | 2 | |
| `+0x4FA` | 6 | `uint64_t` parcial (48 bits?) |
| `+0x500` | 6 | `uint64_t` parcial |

### 3.11 `Game_CheckEndCondition` (0x00404b90) — **Serialização Fim de Jogo**
| Offset | Size |
|--------|------|
| `+0x526` | 1 |
| `+0x524` | 1 |
| `+0x525` | 1 |
| `+0x4F4` | 0x30 (48) | Sobrepõe `Game_UpdateUI`? **Inferência**: Union ou struct aninhada. |

### 3.12 `Game_MainTick` (0x00404bf0) — **Orquestrador do Frame/Tick**
1. Aloca `EntityRuntime` (0x554 bytes) no heap (`FUN_00429480`).
2. `Game_GetFlag` -> Lê flag global do save.
3. `Game_HandleEvent` -> Deserializa **uma** entidade (o player? ou entidade ativa?).
4. `Game_UpdateUI` -> Serializa UI (save) **OU** Atualiza UI (load)? **Contexto**: Como `Game_UpdateEntities` lê, `Game_MainTick` parece ser **Load Single Entity** (transição de nível/carregamento de participante).
5. Lê blocos extras: `+0x508 (16)`, `+0x518 (32)`, `+0x548..+0x550 (9 bytes flags)`, `+0x538 (16)`.
6. Chama `FUN_00423b90(DAT_0044...` (corte no código fornecido) -> Provavelmente `Entity::PostLoad()` ou `AddToWorld()`.

---

## 4. Lógica de Jogo Sintetizada

1.  **Inicialização**: `ResetTransientState` -> `SetTimeScale` (inicia relógio).
2.  **Loop Principal** (`Game_InputAndEventPump`):
    - Processa OS/Input.
    - **Cheats** alteram recursos, tempo, flags de debug.
    - Input empacotado -> `InputManager` -> `UIManager`.
    - `UIManager` retorna *ActionID* validado por bitmask de pré-requisitos.
    - Ações despachadas para `EntityManager` via `FUN_004238a0` (provavelmente `Entity::OnAction(actionId, payload)`).
    - Entidades "sujas" (`flags & 4`) recebem `MarkDirty(-1,-1,-1)` (full update).
    - Entidades "limpas" recebem `UpdateVisual()`.
3.  **Simulação (Tick Lógico)** (Não totalmente no trecho, mas implícito):
    - `SetDaysPerTick` controla velocidade.
    - `Game_UpdateEntities` carrega *todo* o mundo (savegame).
    - `Game_MainTick` carrega *entidade única* (spawn/transição).
4.  **Persistência**:
    - **Save**: `Game_UpdateEntities` (write all) + `Game_UpdateUI` + `Game_CheckEndCondition`.
    - **Load**: `Game_UpdateEntities` (read all) -> aloca buffer -> `Game_HandleEvent` por entidade -> fixup ponteiros via tabela global (`DAT_0044b9fc`).

---

## 5. Plano de Reimplementação em `src/`

### 5.1 Estrutura de Diretórios
```text
src/
├── core/
│   ├── GameState.h/.cpp          // Singleton: tempo, flags, managers
│   ├── TimeManager.h/.cpp        // High-res timer, time scale, days/tick
│   ├── Memory/                   // Allocators (FUN_00429480 wrapper)
│   └── FileSystem/               // Save/Load abstraction (FUN_00438791 wrapper)
├── entity/
│   ├── Entity.h/.cpp             // Base class, vtable (UpdateVisual, MarkDirty)
│   ├── EntityManager.h/.cpp      // Array 1-based, type filtering (0x50-0xE9)
│   ├── Participant.h/.cpp        // Tipo 0x50+ (logic from 0x00404eb0)
│   └── SystemEntity.h/.cpp       // Tipos 0xD, <1 (logic from 0x00404d30, 0x00404e10)
├── input/
│   ├── InputPump.h/.cpp          // Game_InputAndEventPump logic
│   ├── InputManager.h/.cpp       // FUN_0042a510, FUN_0042a9f0, FUN_0042a7b0
│   ├── RawInput.h/.cpp           // FUN_00437cb0 wrapper
│   └── OSMessageQueue.h/.cpp     // FUN_00437ea0 wrapper
├── ui/
│   ├── UIManager.h/.cpp          // FUN_0040aa30, FUN_004238a0, FUN_0040ce90
│   ├── UIState.h/.cpp            // Struct offsets 0x4F4..0x526
│   └── ActionDispatcher.h/.cpp   // Switch 0x004046bd (ActionIDs, bitmask validation)
├── serialization/
│   ├── SaveGame.h/.cpp           // Game_UpdateEntities (Write)
│   ├── LoadGame.h/.cpp           // Game_UpdateEntities (Read) + Game_HandleEvent
│   └── EntitySerializer.h/.cpp   // Per-type serialization (FUN_00404bf0, 0x00404eb0, etc)
└── main.cpp                      // Entry point -> GameState::Run()
```

### 5.2 Mapeamento de Funções Críticas para Métodos

| Endereço / Nome Decompilado | Classe/Método Alvo | Observações |
|----------------------------|-------------------|-------------|
| `ResetTransientState` | `GameState::Reset()` | Init flags. |
| `SetTimeScale` | `TimeManager::Start()` | QueryPerformanceCounter. |
| `SetDaysPerTick` | `TimeManager::SetCompression(int denom)` | Math preservada. |
| `ApplyEntityVisualUpdate` | `EntityManager::UpdateVisuals()` | Virtual `Entity::OnVisualUpdate()`. |
| `MarkEntitiesDirty` | `EntityManager::ForceFullUpdate()` | Virtual `Entity::SetDirtyAll()`. |
| `Game_InputAndEventPump` | `InputPump::RunFrame()` | **Maior complexidade**. Separar: `PumpOS()`, `PumpRaw()`, `ProcessCheats()`, `DispatchToUI()`. |
| `Game_UpdateEntities` (Load) | `LoadGame::LoadWorld(Stream&)` | Factory por `typeId`. Aloca `saveBuffer` pool. |
| `Game_HandleEvent` | `EntitySerializer::Deserialize(Entity*, Stream&, SaveBuffer&)` | Fixup ponteiros via `GlobalEntityRegistry`. |
| `Game_MainTick` | `GameState::LoadSingleEntity(Stream&)` | Aloca `EntityRuntime`, chama `Deserialize`, `PostLoad()`. |
| `Game_UpdateUI` / `Game_CheckEndCondition` | `UIState::Serialize(Stream&)` / `Deserialize` | Struct `UIState` com `#pragma pack(1)`. |
| `FUN_004238a0` | `EntityManager::DispatchAction(EntityID, ActionID, Payload*)` | Lookup entity -> `entity->HandleAction(...)`. |
| `FUN_0040aa30` | `UIManager::PollAction(InputState&)` | Retorna `ActionResult` (enum: None, Simple, Complex, Multi). |

### 5.3 Tipos de Dados Compartilhados (Headers Comuns)

**`core/Types.h`**
```cpp
using EntityID = uint32_t;
using ActionID = uint8_t;
using TimeTick = int64_t; // 64-bit tick counter

#pragma pack(push, 1)
struct PackedInputEvent { uint8_t type; uint8_t subType; uint8_t keyCode; uint8_t keyState; int8_t delta; };
struct UIActionPayload_Base { ActionID id; uint16_t param; };
struct UIActionPayload_Double { ActionID id; uint16_t p1; uint16_t p2; };
struct UIActionPayload_Extra { ActionID id; uint16_t p1; uint8_t b1; uint8_t b2; };
#pragma pack(pop)
```

**`entity/Entity.h`**
```cpp
class Entity {
public:
    virtual ~Entity() = default;
    virtual void UpdateVisual() = 0;           // vtable +0x24
    virtual void MarkDirty(int a, int b, int c) = 0; // vtable +0x78
    virtual bool HandleAction(ActionID, void* payload) = 0; // Via FUN_004238a0
    uint16_t GetTypeId() const { return typeId; }
    bool IsVisualType() const { return typeId >= 0x50 && typeId <= 0xE9; }
    bool IsDirty() const { return flags & 0x04; }
    void SetDirty(bool d) { if(d) flags |= 0x04; else flags &= ~0x04; }
protected:
    uint16_t typeId;
    uint8_t  flags; // bit 2 = dirty
};
```

### 5.4 Implementação do `InputPump::RunFrame()` (Pseudocode C++)

```cpp
void InputPump::RunFrame() {
    MSG msg;
    bool running = true;
    while (running) {
        // 1. OS Messages
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) running = false;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            inputManager->OnOSMessage(msg);
        }

        // 2. Raw Input
        PackedInputEvent rawEvent;
        if (rawInput->ReadNext(rawEvent)) {
            // 3. Cheats / Debug Commands
            if (ProcessCheats(rawEvent)) continue; // Consumido

            // 4. Pack for InputManager
            InputManager::PackedEvent packed;
            packed.count = 1;
            packed.flags = (rawEvent.delta << 1 | rawEvent.keyState) << 1 | rawEvent.keyCode;
            packed.type = rawEvent.type;
            packed.subType = rawEvent.subType;
            inputManager->PushEvent(packed);
        }

        // 5. Consume Processed Input (bindings)
        std::array<int, 26> bindings{};
        inputManager->GetBindings(bindings);

        // 6. Dispatch to UI
        UIManager::ActionResult res = uiManager->PollAction(bindings);
        switch (res.type) {
            case UIManager::ActionResult::Simple:
                entityMgr->DispatchAction(currentEntity, 10, {res.param1, res.param2});
                break;
            case UIManager::ActionResult::Complex:
                if (uiManager->ValidatePrerequisites(res.actionId)) { // Bitmask 0x1F check
                    entityMgr->DispatchAction(currentEntity, res.actionId, res.payload);
                } else {
                    uiManager->CancelAction(); // FUN_0040ce90
                }
                break;
            case UIManager::ActionResult::Idle:
                uiManager->OnIdle();
                break;
        }

        // 7. Entity Visual Updates (could be separate render thread/tick)
        entityMgr->UpdateVisuals(); // ApplyEntityVisualUpdate
        // entityMgr->ForceDirtyUpdate(); // MarkEntitiesDirty (called when needed)
    }
}
```

### 5.5 Serialização (Save/Load) - Pontos Chave

1.  **Two-Phase Load**:
    - Fase 1: `LoadGame::LoadWorld` lê *headers* (typeId, count), aloca `EntityRuntime` pool, lê *blob* bruto para `SaveBuffer` (memória linear).
    - Fase 2: Para cada entidade, `EntitySerializer::Deserialize` lê do `Stream` (que aponta para offsets no `SaveBuffer`), resolve handles (`GlobalRegistry::Resolve(handle)`) e fixa ponteiros relativos (`bufferBase + offset * 2`).

2.  **SaveBuffer**: `std::vector<uint16_t>` (já que alocação é `size * 2` e offsets multiplicam por 2). **Inferência**: Dados armazenados como `uint16_t` (words).

3.  **Versionamento**: `Game_GetFlag` lê 1 byte inicial. Usar para `SaveVersion`.

---

## 6. Riscos e Pendências (inferência)

1.  **`FUN_00423b90` truncado**: Final de `Game_MainTick`. Provavelmente `EntityManager::RegisterEntity(Entity*)` ou `World::AddEntity()`. **Ação**: Buscar assinatura no binário completo.
2.  **Tabela Global `DAT_0044b9fc`**: Estrutura complexa (`+0x1480c`, `+0x15c50`, `*0x144`, `*0x14`). Provavelmente `EntityTemplateRegistry` ou `ArchetypeTable`. **Ação**: Reversar `FUN_00404e10`/`0x00404eb0` para entender layout.
3.  **`FUN_0040ce90` (UI Cancel)**: Limpa estado de arraste/seleção? **Ação**: Implementar `UIManager::ClearPendingAction()`.
4.  **Concorrência**: Código original single-threaded. Reimplantação moderna pode separar `InputPump` (Main Thread) de `SimulationTick` (Fixed Timestep Thread) e `Render` (Render Thread). Requer `GameState` thread-safe (atomics/locks para flags `timeScaleActive`, `debugFlag`).
5.  **Magic Numbers**: `0x50`, `0xE9`, `0x1F` (bitmask), `0x2A` (UI Action Byte). Definir `enum class EntityType : uint16_t` e `enum class UIActionByte : uint8_t`.

---

## 7. Próximos Passos Imediatos

1.  Criar `src/core/GameState.h` com structs `GameConfig`, `TimeState`.
2.  Implementar `TimeManager` com `std::chrono::high_resolution_clock`.
3.  Definir `Entity` base + `EntityManager` (vector + free list para índices estáveis).
4.  Implementar `InputPump` com backend SDL2/GLFW ou Win32 direto (para fidelidade).
5.  Escrever `SaveBuffer` (vector<uint16_t>) e `EntitySerializer` virtual por tipo.
6.  Testar **Load World** -> **Run Frame** -> **Save World** -> **Compare Binário** (round-trip).