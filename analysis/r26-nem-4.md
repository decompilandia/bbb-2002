# Relatório de Análise: BBB 2002 (DirectDraw 2D) - Trecho Decompilado

## 1. Funções Presentes

| Endereço | Nome Provável | Papel |
| :--- | :--- | :--- |
| `0x00402f20` | `AI_SelectRandomValidAction` | Coleta slots de entidade válidos (tipos específicos), checa pré-condições e flags, seleciona um aleatoriamente e adiciona à fila de ações. |
| `0x00403030` | `AI_TryAction_Slot15_Fallback` | Tenta adicionar ação do slot `0x15` (tipo `0x1E`); se fila vazia, chama fallback `FUN_00402b10`. |
| `0x004030a0` | `AI_TryAction_Slot33` | Tenta adicionar ação do slot `0x33` (tipo `0x1E`) com checagem extra de byte de retorno (`0x1E`). |
| `0x00403100` | `AI_TryAction_Slot39` | Tenta adicionar ação do slot `0x39` (tipo `0x1C`). |
| `0x00403160` | `AI_TryRandomizedAction_3C_3E` | Sorteia entre slots `0x3C`/`0x3E` (50% cada), checa flags, adiciona como tipo `0x26`. |
| `0x004031e0` | `AIState_Zero` | Zera 3 arrays de 13 `dword` + 1 `dword` final (160 bytes) — reset de estado de IA/pathfinding. |
| `0x00403210` | `SoundEngine_InitState` | Inicializa struct `SoundEngine` (handles, volume, thread, flags) e zera global `g_pSoundSystem`. |
| `0x00403240` | `SoundEngine_Init` | Inicialização completa: alloc engine, carrega `BBBSOUND.DAT`/`_SOUND_`, cria 3 events, thread de mixer (`0x403b70`), init mixer (`FUN_004359a0`), carrega `BBBMUSIC.DAT`, chama `Music_Init` (`FUN_00403620`). |
| `0x00403460` | `SoundEngine_Shutdown` | Sinaliza event[0], aguarda thread morrer, fecha 3 handles, limpa vozes (`FUN_00403700`), libera engine (`FUN_00434b90`...), zera struct. |
| `0x00403530` | `Sound_SetVolume` | Ajusta volume master (0-100) → escala interna (0-75), aplica no device via vtable `+0x3C`/`+0x40`. |
| `0x004035b0` | `Sound_Play` | Toca som `param_1` com volume `param_2` escalado pelo master (`this+0x20`). Retorna handle/voice ID. |
| `0x00403600` | `Sound_Stop` | Para voz `param_1` via `FUN_004354e0` se engine ativo. |

---

## 2. Estruturas / Globais com Offsets Observados

### `SoundEngine` (passado como `this`/`param_1` nas funcs de som)
```c
typedef struct SoundEngine {
    int         field_0;           // +0x00  init 0
    HANDLE      hEvent_Shutdown;   // +0x04  param_1[1]  (CreateEvent)
    HANDLE      hEvent_2;          // +0x08  param_1[2]
    HANDLE      hEvent_3;          // +0x0C  param_1[3]
    int         field_10;          // +0x10  init 0
    int         field_14;          // +0x14  init 0
    int         nChannelGroup;     // +0x18  índice canal/grupo p/ SetVolume
    int         nScaledVolume;     // +0x1C  vol * 75 / 100
    int         nMasterVolume;     // +0x20  vol 0-100
    int         field_24;          // +0x24  init 0
    int         field_28;          // +0x28  init 0x4B (75)
    int         field_2C;          // +0x2C  init 100
    // ... gap ...
    HANDLE      hMixerThread;      // +0x34  param_1[0xD] (CreateThread)
    int         hMixerVoice;       // +0x38  param_1[6]  (ret FUN_004359a0)
} SoundEngine; // size >= 0x3C
```

### `AIState` (param_1 de `ZeroAIState`)
```c
typedef struct AIState {
    uint32_t    arr1[13];  // +0x00
    uint32_t    arr2[13];  // +0x34
    uint32_t    arr3[13];  // +0x68
    uint32_t    field_9C;  // +0x9C
} AIState; // size 0xA0 (160 bytes)
```

### Globais Críticos
| Símbolo | Endereço | Uso Observado |
| :--- | :--- | :--- |
| `g_pEntityManager` | `DAT_0044958c` | `+0x38`: contagem entidades; `+0x40`: array `Entity**` (1-based index). |
| `g_ActionCandidateBuffer` | `DAT_004482e0` | Buffer `uint16_t[]` para slots candidatos (escrito por `AI_SelectRandomValidAction`). |
| `g_RNGState` | `DAT_004495ac` | Passado para `RNG_Range` (`FUN_004378e0`). |
| `g_pSoundSystem` | `DAT_00448360` | Ponteiro para engine de som global (vtable + dados). `0` = não inicializado. |
| `g_PathBuffer` | `DAT_00448364` | Buffer temporário paths (ex: `"\\s_BBBSOUND.DAT"`). |
| `g_LogContext` | `DAT_004495d0` | Contexto para `LogError` (`FUN_00429e30`). |
| `g_MemHeap` | `DAT_00449350` | Heap para `Mem_Alloc`/`Mem_Free` (`FUN_00429480`/`FUN_00429a40`). |

---

## 3. Mapeamento para Módulos `src/` e Lacunas

| Função | Módulo Alvo | O que Falta / Implementar |
| :--- | :--- | :--- |
| `AI_SelectRandomValidAction`<br>`AI_TryAction_*` | `src/fsm/ai_action_select.c`<br>(ou `src/object/ai_behavior.c`) | **Tipos de Ação/Slot**: `enum ActionType { ACT_28=0x28, ACT_1E=0x1E, ACT_1C=0x1C, ACT_26=0x26 };`<br>`enum EntitySlot { SLOT_15=0x15, SLOT_33=0x33, SLOT_39=0x39, SLOT_3C=0x3C, SLOT_3E=0x3E };`<br>**Entidade**: `Entity_GetType(slot)`, `Entity_CheckPreconditions(entity, slot, &flags)`.<br>**Flags**: bitmask `0x100, 0x200, 0x400, 0x800, 0x1000` → `enum PrecondFlags`.<br>**Fila de Ação**: `ActionQueue_Push(queue, type, slot)` (formato 5 bytes/entry: `u8 type; u16 slot; u16 pad?`). |
| `AIState_Zero` | `src/fsm/ai_state.c` | Definir `AIState` struct. Chamar no `FSM_EnterState` ou `Object_ResetAI`. |
| `SoundEngine_InitState`<br>`SoundEngine_Init`<br>`SoundEngine_Shutdown` | `src/sound/sound_engine.c` | **Engine API**: `SoundSys_Create(heap)`, `SoundSys_Init(engine, archive)`, `SoundSys_OpenArchive(engine, "_SOUND_")`, `SoundSys_CreateMixer(engine, fmt, freq)`, `SoundSys_Destroy(engine)`.<br>**Thread**: `MixerThread_Proc` (`0x403b70` — **ausente**).<br>**Events**: 3 manual-reset events (shutdown, cmd, done?).<br>**Music**: `Music_Init(engine, "BBBMUSIC.DAT", "_MUSIC_")` (`FUN_00403620` — **ausente**).<br>**Cleanup**: `Mixer_FreeVoices` (`FUN_00403700` — **ausente**). |
| `Sound_SetVolume`<br>`Sound_Play`<br>`Sound_Stop` | `src/sound/sound_mixer.c`<br>(API pública em `src/sound/sound.h`) | **VTable Offsets**: `IDirectSoundBuffer_SetVolume` (+0x3C), `IDirectSoundBuffer_Play` (+0x40?) — **confirmar com SDK DirectSound**.<br>**Device Lookup**: `g_pSoundSystem->devices[channel_group]`.<br>**Volume Scaling**: Master 0-100 → DSBVOLUME (-10000..0) ou escala 0-75 observada. |

---

## 4. Pseudocódigo C99 Limpo (Pronto para Integração)

```c
/* ================================================================
 * src/fsm/ai_action_select.c
 * ================================================================ */
#include "ai_action_select.h"
#include "entity.h"       // Entity_GetType, Entity_CheckPreconditions
#include "rng.h"          // RNG_Range
#include "action_queue.h" // ActionQueue_Push

/* Tipos de ação observados (inferência) */
typedef enum ActionType {
    ACT_MOVE_RANDOM   = 0x28, // UnknownHelper00402f20
    ACT_INTERACT_1E   = 0x1E, // Slot 0x15, 0x33
    ACT_USE_ITEM_1C   = 0x1C, // Slot 0x39
    ACT_EMOTE_26      = 0x26  // Slot 0x3C/0x3E
} ActionType;

/* Flags de pré-condição (bitmask observado) */
#define PRECOND_FLAG_A  0x100
#define PRECOND_FLAG_B  0x200
#define PRECOND_FLAG_C  0x400
#define PRECOND_FLAG_D  0x800
#define PRECOND_FLAG_E  0x1000
#define PRECOND_ALL     (PRECOND_FLAG_A|PRECOND_FLAG_B|PRECOND_FLAG_C|PRECOND_FLAG_D|PRECOND_FLAG_E)

/* Tipos de entidade válidos para seleção aleatória (inferência) */
static const uint16_t kValidEntityTypes[] = {
    0x22, 0x23, 0x17, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x34, 0x35
};

void AI_SelectRandomValidAction(void *pAIContext, int *pActionCount, uint8_t *pActionQueue)
{
    EntityManager *mgr = g_pEntityManager; // DAT_0044958c
    if (!mgr || mgr->field_1FC >= 0xC3501) return; // Check obscuro (inferência: timer/phase)

    uint16_t candidates[256]; // DAT_004482e0 (tamanho assumido)
    int nCandidates = 0;

    // Loop 1-based no array de entidades
    for (int i = 1; i < mgr->nEntityCount; ++i) { // mgr->nEntityCount = *(int*)((char*)mgr + 0x38)
        Entity *ent = mgr->ppEntities[i];           // mgr->ppEntities = *(Entity***)((char*)mgr + 0x40)
        if (!ent) continue;

        uint16_t type = Entity_GetType(ent);
        bool bValidType = false;
        for (size_t k = 0; k < ARRAY_SIZE(kValidEntityTypes); ++k)
            if (type == kValidEntityTypes[k]) { bValidType = true; break; }
        if (!bValidType) continue;

        uint32_t flags = 0;
        if (!Entity_CheckPreconditions(pAIContext, (uint16_t)i, (char*)&flags)) continue;
        if ((flags & PRECOND_ALL) != PRECOND_ALL) continue;

        candidates[nCandidates++] = (uint16_t)i;
    }

    if (nCandidates > 0) {
        int idx = RNG_Range(g_RNGState, nCandidates); // FUN_004378e0
        uint16_t chosenSlot = candidates[idx];

        // Formato queue: [u8 type][u16 slot][u16 pad?] = 5 bytes/entry
        pActionQueue[*pActionCount * 5 + 0] = ACT_MOVE_RANDOM; // 0x28
        *(uint16_t*)(pActionQueue + *pActionCount * 5 + 3) = chosenSlot; // offset 3 confirmado
        (*pActionCount)++;
    }
}

void AI_TryAction_Slot15_Fallback(void *pAIContext, int *pActionCount, uint8_t *pActionQueue)
{
    uint32_t flags = 0;
    if (Entity_CheckPreconditions(pAIContext, 0x15, (char*)&flags)) {
        if ((flags & PRECOND_ALL) == PRECOND_ALL) {
            pActionQueue[*pActionCount * 5 + 0] = ACT_INTERACT_1E; // 0x1E
            *(uint16_t*)(pActionQueue + *pActionCount * 5 + 3) = 0x15;
            (*pActionCount)++;
        }
    }
    if (*pActionCount == 0) {
        FUN_00402b10(pAIContext, pActionCount, pActionQueue); // Fallback externo
    }
}

void AI_TryAction_Slot33(void *pAIContext, int *pActionCount, uint8_t *pActionQueue)
{
    uint32_t flags = 0;
    // Retorno em (char)param_1 == 0x1E (inferência: byte de resultado específico)
    char extraCheck = 0;
    if (Entity_CheckPreconditions(pAIContext, 0x33, &extraCheck)) {
        if (extraCheck == 0x1E && (flags & PRECOND_ALL) == PRECOND_ALL) {
            pActionQueue[*pActionCount * 5 + 0] = ACT_INTERACT_1E; // 0x1E
            *(uint16_t*)(pActionQueue + *pActionCount * 5 + 3) = 0x33;
            (*pActionCount)++;
        }
    }
}

void AI_TryAction_Slot39(void *pAIContext, int *pActionCount, uint8_t *pActionQueue)
{
    uint32_t flags = 0;
    if (Entity_CheckPreconditions(pAIContext, 0x39, (char*)&flags)) {
        if ((flags & PRECOND_ALL) == PRECOND_ALL) {
            pActionQueue[*pActionCount * 5 + 0] = ACT_USE_ITEM_1C; // 0x1C
            *(uint16_t*)(pActionQueue + *pActionCount * 5 + 3) = 0x39;
            (*pActionCount)++;
        }
    }
}

void AI_TryRandomizedAction_3C_3E(void *pAIContext, int *pActionCount, uint8_t *pActionQueue)
{
    uint16_t slot = (RNG_Range(g_RNGState, 100) < 50) ? 0x3C : 0x3E; // 0x32 = 50
    uint32_t flags = 0;
    if (Entity_CheckPreconditions(pAIContext, slot, (char*)&flags)) {
        if ((flags & PRECOND_ALL) == PRECOND_ALL) {
            pActionQueue[*pActionCount * 5 + 0] = ACT_EMOTE_26; // 0x26
            *(uint16_t*)(pActionQueue + *pActionCount * 5 + 3) = slot;
            (*pActionCount)++;
        }
    }
}

/* ================================================================
 * src/fsm/ai_state.c
 * ================================================================ */
#include "ai_state.h"

void AIState_Zero(AIState *pState)
{
    // 3 arrays de 13 dwords + 1 dword
    memset(pState->arr1, 0, sizeof(pState->arr1));
    memset(pState->arr2, 0, sizeof(pState->arr2));
    memset(pState->arr3, 0, sizeof(pState->arr3));
    pState->field_9C = 0;
}

/* ================================================================
 * src/sound/sound_engine.c
 * ================================================================ */
#include "sound_engine.h"
#include "sound_sys.h"     // SoundSys_Create, Init, OpenArchive, CreateMixer, Destroy
#include "music.h"         // Music_Init
#include "mem.h"           // Mem_Alloc, Mem_Free
#include "log.h"           // Log_Error
#include <windows.h>

// Forward: Thread proc @ 0x403b70 (ausente)
DWORD WINAPI MixerThread_Proc(LPVOID lpParam);

bool SoundEngine_Init(SoundEngine *pEng)
{
    SoundEngine_Shutdown(pEng); // Safe reinit

    // Alloc sistema de som (size 0x508)
    void *pSysMem = Mem_Alloc(g_MemHeap, 0x508, "E:\\WORK\\VSS\\APP\\BBB\\Class.cpp", 0x2E);
    if (!pSysMem) { g_pSoundSystem = NULL; goto Fail; }

    g_pSoundSystem = SoundSys_Create(pSysMem);
    if (!g_pSoundSystem) { Log_Error(g_LogContext, "Class.cpp", 0x30, 800); goto Fail; }

    if (!SoundSys_Init(g_pSoundSystem)) { Log_Error(g_LogContext, "Class.cpp", 0x37, 0x325); goto Fail; }

    // Load sound archive
    Path_Build(g_PathBuffer, "\\s_BBBSOUND.DAT"); // FUN_004381e5
    if (!SoundSys_OpenArchive(g_pSoundSystem, g_PathBuffer, "_SOUND_")) {
        Log_Error(g_LogContext, "Class.cpp", 0x3F, 0x321); goto Fail;
    }

    // Create 3 sync events (manual reset, initial non-signaled)
    for (int i = 0; i < 3; ++i) {
        pEng->hEvents[i] = CreateEventA(NULL, TRUE, FALSE, NULL);
        if (!pEng->hEvents[i]) { Log_Error(g_LogContext, "Class.cpp", 0x48, 0x322); goto Fail; }
    }

    // Create mixer thread
    pEng->hMixerThread = CreateThread(NULL, 0x1000, MixerThread_Proc, pEng, 0, NULL);
    if (pEng->hMixerThread == INVALID_HANDLE_VALUE) {
        Log_Error(g_LogContext, "Class.cpp", 0x50, 0x323); goto Fail;
    }
    SetThreadPriority(pEng->hMixerThread, THREAD_PRIORITY_ABOVE_NORMAL); // 1

    // Create primary mixer/voice
    pEng->hMixerVoice = SoundSys_CreateMixer(g_pSoundSystem, 0x5622, 0x10, 1, 0x56220); // FUN_004359a0
    if (!pEng->hMixerVoice) { Log_Error(g_LogContext, "Class.cpp", 0x58, 0x324); goto Fail; }

    // Init Music
    Path_Build(g_PathBuffer, "\\s_BBBMUSIC.DAT");
    Music_Init(pEng, g_PathBuffer, "_MUSIC_"); // FUN_00403620

    // Defaults
    pEng->nChannelGroup = 0;
    pEng->nMasterVolume = 100;
    pEng->nScaledVolume = 75; // 0x4B
    return true;

Fail:
    SoundEngine_Shutdown(pEng);
    return false;
}

void SoundEngine_Shutdown(SoundEngine *pEng)
{
    // Signal shutdown event (hEvents[0] == param_1[1])
    if (pEng->hMixerThread) {
        SetEvent(pEng->hEvents[0]);
        // Busy wait for thread handle clear (thread zera param_1[0xD] ao sair)
        while (pEng->hMixerThread) Sleep(100);
    }

    for (int i = 0; i < 3; ++i) {
        if (pEng->hEvents[i]) CloseHandle(pEng->hEvents[i]), pEng->hEvents[i] = NULL;
    }

    Mixer_FreeAllVoices(pEng); // FUN_00403700

    if (g_pSoundSystem) {
        SoundSys_StopAll(g_pSoundSystem);
        SoundSys_FreeMixer(g_pSoundSystem, pEng->hMixerVoice); // FUN_00435b70
        SoundSys_Shutdown(g_pSoundSystem);                     // FUN_004346a0
        Mem_Free(g_MemHeap, g_pSoundSystem, "E:\\WORK\\VSS\\APP\\BBB\\Class.cpp", 0x84); // FUN_00429a40
        g_pSoundSystem = NULL;
    }

    memset(pEng, 0, sizeof(*pEng));
    pEng->nScaledVolume = 75;
    pEng->nMasterVolume = 100;
}

/* ================================================================
 * src/sound/sound_mixer.c
 * ================================================================ */
#include "sound.h"
#include "sound_sys.h" // SoundSys_PlaySound, SoundSys_StopSound

// this = SoundEngine*
void Sound_SetVolume(SoundEngine *pEng, int nVolume0_100)
{
    if (!g_pSoundSystem) return;

    pEng->nMasterVolume = nVolume0_100;
    pEng->nScaledVolume = (nVolume0_100 * 75) / 100; // 0x4B = 75

    // Device lookup: g_pSoundSystem->devices[pEng->nChannelGroup]
    // VTable: +0x3C = SetVolume, +0x40 = Commit/Apply (inferência DirectSound)
    IDirectSoundBuffer **ppDevice = (IDirectSoundBuffer**)((char*)g_pSoundSystem + 0xC + pEng->nChannelGroup * 8);
    if (*ppDevice) {
        // DSBVOLUME_MIN = -10000, MAX = 0. Escala 0-75 -> -10000..0? Ou tabela pré-calculada.
        // Código usa tabela: *(DWORD*)(g_pSoundSystem + 0x1AC + scaledVol * 4)
        long dsVol = *(long*)((char*)g_pSoundSystem + 0x1AC + pEng->nScaledVolume * 4);
        (*ppDevice)->lpVtbl->SetVolume(*ppDevice, dsVol);
        (*ppDevice)->lpVtbl->SetCurrentPosition(*ppDevice, 0); // +0x40 inferido
    }
}

// this = SoundEngine*
int Sound_Play(SoundEngine *pEng, int nSoundID, int nVolume0_100)
{
    if (!g_pSoundSystem || nVolume0_100 <= 0) return 0;

    // Volume final = (MasterVol * SoundVol) / 100
    // MasterVol em pEng->nMasterVolume (0-100) ou nScaledVolume?
    // Código usa pEng->nMasterVolume (offset 0x20)
    uint32_t finalVol = (pEng->nMasterVolume * nVolume0_100) / 100;
    return SoundSys_PlaySound(g_pSoundSystem, nSoundID, finalVol, finalVol); // FUN_00434e50
}

void Sound_Stop(int nVoiceHandle)
{
    if (g_pSoundSystem && nVoiceHandle)
        SoundSys_StopSound(g_pSoundSystem, nVoiceHandle); // FUN_004354e0
}
```

---

## 5. Riscos e Inferências (Marcados)

1.  **`Entity_CheckPreconditions` Signature** `(inferência)`: Assumido `bool (void* ctx, uint16_t slot, char* out_flags)`. O uso de `param_1` como `in/out` (ponteiro para `uint32_t` flags e `char` extra check) é confuso no decompilado; unifiquei em `uint32_t*`.
2.  **Action Queue Layout** `(inferência)`: Escrita em `param_3 + count*5`: `byte type` @ offset 0, `uint16_t slot` @ offset 3. Bytes 1-2 e 5 não escritos (padding/outros campos?).
3.  **`g_pEntityManager` Offsets** `(inferência)`: `0x38`=count, `0x40`=array ptr, `0x1FC`=check limit. Estrutura real desconhecida.
4.  **RNG `FUN_004378e0`** `(inferência)`: Assumido `int RNG_Range(void* state, int max)` retornando `[0, max-1]`.
5.  **Sound VTable Offsets** `(inferência)`: `+0x3C` (SetVolume), `+0x40` (SetCurrentPosition/Play?). Baseado em `IDirectSoundBuffer` vtable padrão, mas ordem pode variar.
6.  **Volume Table** `(inferência)`: `g_pSoundSystem + 0x1AC` aponta para tabela `LONG[76]` mapeando `0..75` → `DSBVOLUME`. Não verificada.
7.  **Thread Proc `0x403b70`** `(ausente)`: Crítico para `SoundEngine_Init`. Deve consumir `hEvents[0]` (shutdown), processar queue de comandos, chamar `IDirectSoundBuffer` methods.
8.  **`Music_Init` (`FUN_00403620`)** `(ausente)`: Necessário para música.
9.  **`Mixer_FreeAllVoices` (`FUN_00403700`)** `(ausente)`: Necessário no shutdown.
10. **Magic Numbers** `(inferência)`: Action Types (`0x28, 0x1E...`), Slots (`0x15, 0x33...`), Entity Types (`0x22...`), Flags (`0x100...`). Requer engenharia reversa de scripts/dados para nomes semânticos.
11. **Calling Convention** `(inferência)`: `__fastcall` (ECX/EDX) para `ZeroAIState`, `SoundEngine_InitState`, `SoundEngine_Init`, `SoundEngine_Shutdown`. `__thiscall` (ECX) para `Sound_SetVolume`, `Sound_Play`. `cdecl` para `Sound_Stop`. Ajustar para compilador alvo (MSVC x86).
12. **`FUN_00402b10` Fallback** `(ausente)`: Chamado em `AI_TryAction_Slot15_Fallback` se fila vazia.