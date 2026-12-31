# Relatório de Análise: Subsistema de Música/Streaming (BBB 2002)

**Arquivo:** `decomp/filtered/clean-03.c` (trecho 00403620–004040f0)  
**Foco:** Implementação jogável — integração direta no `src/sound/`, `src/dat/`, `src/game/`.

---

## 1. Funções Presentes

| Endereço | Nome Provável | Assinatura (reconstruída) | Papel |
|---|---|---|---|
| 00403620 | `Music_LoadBank` | `bool __thiscall(MusicContext* this, int bankId, byte* filename)` | Abre arquivo .VSS/.BNK, lê índice de faixas, aloca tabela de offsets, prepara streaming. |
| 00403700 | `Music_FreeBank` | `void __fastcall(MusicContext* this)` | Para streaming, libera arquivo, memória da tabela, zera contexto. |
| 00403750 | `Music_PlayTrack` | `void __thiscall(MusicContext* this, int trackIndex)` | Inicia reprodução de faixa (com loop), configura volume/pan via DirectSound, dispara 1º buffer. |
| 00403830 | `Music_StopOrReset` | `void __fastcall(MusicContext* this)` | Para voz DirectSound, reseta cursores, sinaliza eventos de parada. |
| 004038a0 | `Music_GetState` | `void __cdecl(int a1, char* buf, int len)` | Wrapper de log/debug (delega para `Log_Error`). |
| 004038c0 | `Music_StreamNextChunk` | `void __fastcall(MusicContext* this)` | **Thread de streaming**: espera 3 eventos (stop, buffer0, buffer1), chama `Music_FeedBuffer` p/ buffer livre. |
| 00403940 | `Music_FeedBuffer` | `void __thiscall(MusicContext* this, char* dstBuf)` | Core do double-buffer: lê do arquivo p/ buffer DirectSound, trata fim-de-faixa, loop, silêncio. |
| 00403b60 | `Music_IsFinished` | `bool __fastcall(MusicContext* this)` | Retorna `nextTrackIndex == 0` (marcador de fim de playlist/loop). |
| 00403b70 | `SoundThreadProc` | `void __cdecl(void* param)` | Entry point da thread: chama `Music_StreamNextChunk`, zera flag `threadActive` ao sair. |
| 00403b90 | `SoundEngine_ProcessCommands` | *(corpo truncado no prompt)* | Processa fila de comandos (play/stop/setvol) vinda do game thread. |
| 00403e40 | `SoundEngine_UpdateMusic` | *(corpo truncado no prompt)* | Atualiza estado global de música (transições, fade, re-trigger). |
| 004040f0 | `GameClock_Update` | *(corpo truncado no prompt)* | Step do relógio do jogo; provavelmente drive de `SoundEngine_UpdateMusic`. |

> **Nota:** Os 3 últimos corpos devem vir de `decomp/filtered/clean-03.c` completo; aqui marcados como **truncados**.

---

## 2. Estruturas / Globais com Offsets Observados

### `MusicContext` (tamanho ≥ 0x38 bytes)
| Offset | Tipo | Uso Observado |
|---|---|---|
| +0x00 | `TrackEntry*` | Ponteiro p/ tabela de faixas (alocada em `Music_LoadBank`). |
| +0x04 | `HANDLE` | Evento 0 — **Stop/Exit** (wait em `StreamNextChunk`). |
| +0x08 | `HANDLE` | Evento 1 — **Buffer 0 pronto** (sinalizado por DS ao terminar reprodução). |
| +0x0C | `HANDLE` | Evento 2 — **Buffer 1 pronto**. |
| +0x10 | `FILE*` | Handle do arquivo de banco aberto (`File_Open`). |
| +0x14 | `uint32_t` | Número de faixas no banco (lido no header). |
| +0x18 | `int` | Índice da voz/buffer no `SoundEngine` (usado p/ indexar `DAT_00448360 + 0xc + idx*8`). |
| +0x1c | `int` | Índice de volume/pan table (usado em `DAT_00448360 + 0x1ac + idx*4`). |
| +0x24 | `int` | **Cursor absoluto no arquivo** (bytes já lidos da faixa atual). |
| +0x28 | `int` | Bytes já consumidos no chunk atual (para split entre faixas). |
| +0x2c | `int` | **CurrentTrack** (-1 = parado, senão índice 0-based). |
| +0x30 | `int` | **NextTrack** (-1 = fim, 0 = loop p/ 1ª faixa, >0 = próxima). |
| +0x34 | `int` | **ThreadActive** flag (0 = thread morta, setado em `SoundThreadProc`). |

### `TrackEntry` (8 bytes/entrada, array de `trackCount`)
| Offset | Tipo | Significado |
|---|---|---|
| +0x00 | `uint32_t` | Offset absoluto no arquivo (bytes do início do data chunk). |
| +0x04 | `uint32_t` | Tamanho da faixa em bytes. |

### Globais
| Símbolo | Endereço | Papel |
|---|---|---|
| `g_SoundEngine` | `DAT_00448360` | Instância global do motor DirectSound (vtable + array de vozes). |
| `g_LogCtx` | `DAT_004495d0` / `DAT_00449350` | Contextos de log/erro (passados p/ `Log_Error`). |
| `g_SourceFile` | `s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac` | String `"E:\\WORK\\VSS\\APP\\BBB\\Class.cpp"` p/ debug. |

---

## 3. Mapeamento p/ Módulos `src/` Atuais

| Função | Módulo Alvo | O que Falta / Ação Necessária |
|---|---|---|
| `Music_LoadBank` / `FreeBank` | `src/sound/music.c` | Implementar `MusicContext` struct, `TrackEntry`, wrappers `File_Open/Read/Seek/Close/Tell`, `Mem_Alloc/Free`. |
| `Music_PlayTrack` / `StopOrReset` | `src/sound/music.c` | Bindings DirectSound: `IDirectSoundBuffer8` vtable offsets (Stop, SetCurrentPosition, SetVolume, SetPan, Play, Restore, Lock/Unlock). |
| `Music_StreamNextChunk` / `SoundThreadProc` | `src/sound/music_thread.c` | Criação de thread (`CreateThread`), 3 eventos (`CreateEvent`), loop `WaitForMultipleObjects`. |
| `Music_FeedBuffer` | `src/sound/music.c` | Lógica de double-buffer, split fim-de-faixa, silêncio, loop. Requer `SoundEngine_LockBuffer` (wrapper `IDirectSoundBuffer8::Lock`). |
| `SoundEngine_ProcessCommands` | `src/sound/engine.c` | Fila thread-safe (ring buffer) de comandos `SND_CMD {type, track, vol, ...}`. |
| `SoundEngine_UpdateMusic` | `src/sound/engine.c` | Máquina de estado de música global (crossfade, transição de cena). |
| `GameClock_Update` | `src/game/clock.c` | Step fixo (ex: 16.6ms), chama `SoundEngine_UpdateMusic`. |
| `File_*` / `Mem_*` | `src/dat/file.c` `src/dat/mem.c` | Implementação real (Win32 `CreateFile`, `ReadFile`, `SetFilePointer`, `HeapAlloc`). |
| `Log_Error` | `src/dat/log.c` | Formatação com arquivo/linha (já passa `__FILE__`/`__LINE__` hardcoded). |

---

## 4. Pseudocódigo C99 Limpo (Pronto p/ Integrar)

### 4.1 Tipos & Constantes
```c
/* src/sound/music_types.h */
#pragma once
#include <windows.h>
#include <stdint.h>
#include <stdbool.h>

#define STREAM_CHUNK_SIZE 0x2B110  /* 176400 bytes = 4s @ 44.1kHz 16-bit stereo? */

typedef struct { uint32_t offset; uint32_t size; } TrackEntry;

typedef struct MusicContext {
    TrackEntry*      trackTable;      /* +0x00 */
    HANDLE           hEventStop;      /* +0x04 */
    HANDLE           hEventBuf0;      /* +0x08 */
    HANDLE           hEventBuf1;      /* +0x0C */
    FILE*            bankFile;        /* +0x10 */
    uint32_t         trackCount;      /* +0x14 */
    int              voiceIndex;      /* +0x18 */
    int              volIndex;        /* +0x1C */
    int              fileCursor;      /* +0x24 */
    int              chunkConsumed;   /* +0x28 */
    int              curTrack;        /* +0x2C (-1=stopped) */
    int              nextTrack;       /* +0x30 (-1=end, 0=loop) */
    int              threadActive;    /* +0x34 */
} MusicContext;

/* Opaque DirectSound voice handle (vtable offsets conhecidos) */
typedef struct DSVoice DSVoice;
struct DSVoice {
    void** vtbl;
    /* offsets usados:
     * 0x30: Play(flags)
     * 0x34: SetCurrentPosition(pos)
     * 0x3C: SetVolume(vol)
     * 0x40: SetPan(pan)
     * 0x48: Stop()
     * 0x4C: UnlockBuffer(ptr1, len1, ptr2, len2)
     * 0x50: Restore()
     */
};
```

### 4.2 Wrappers de Arquivo / Memória (`src/dat/file.c`, `src/dat/mem.c`)
```c
/* Inferidos dos calls: FUN_0042a170, 00438791, 00429480, 0043860e, 004388a8, 00438925 */
FILE* File_Open(int bankId, const byte* filename);          /* 0042a170 */
size_t File_Read(void* dst, size_t elemSize, size_t count, FILE* f); /* 00438791 */
void*  Mem_Alloc(void* heapCtx, size_t size, const char* dbgFile, int dbgLine); /* 00429480 */
long   File_Tell(FILE* f);                                  /* 0043860e */
void   File_Close(FILE* f);                                 /* 004388a8 */
int    File_Seek(FILE* f, long offset, int origin);         /* 00438925 -> fseek */
void   Log_Error(void* logCtx, int code, const char* dbgFile, int dbgLine, int extra); /* 00429e30 */
```

### 4.3 `Music_LoadBank` / `Music_FreeBank`
```c
/* src/sound/music.c */
bool Music_LoadBank(MusicContext* ctx, int bankId, const byte* filename)
{
    Music_FreeBank(ctx);

    ctx->bankFile = File_Open(bankId, filename);
    if (!ctx->bankFile) {
        Log_Error(g_LogCtx, 0x326, "Class.cpp", 0xCB, 0);
        return false;
    }

    /* Lê header: primeiro DWORD = trackCount */
    if (File_Read(&ctx->trackCount, 4, 1, ctx->bankFile) != 1) goto fail;

    ctx->trackTable = Mem_Alloc(g_MemHeap, ctx->trackCount * sizeof(TrackEntry), "Class.cpp", 0xD1);
    if (!ctx->trackTable) goto fail;

    /* Lê array de TrackEntry (8 bytes cada) */
    if (File_Read(ctx->trackTable, 8, ctx->trackCount, ctx->bankFile) != ctx->trackCount) goto fail;

    /* Converte offsets relativos p/ absolutos (base = posição atual no arquivo) */
    long dataBase = File_Tell(ctx->bankFile);
    for (uint32_t i = 0; i < ctx->trackCount; ++i)
        ctx->trackTable[i].offset += dataBase;

    /* Inicializa estado */
    ctx->curTrack = -1;
    ctx->nextTrack = -1;
    ctx->fileCursor = 0;
    ctx->chunkConsumed = 0;
    return true;

fail:
    Music_FreeBank(ctx);
    Log_Error(g_LogCtx, 800, "Class.cpp", 0xD4, 0);
    return false;
}

void Music_FreeBank(MusicContext* ctx)
{
    Music_StopOrReset(ctx);
    if (ctx->trackTable) {
        Mem_Free(g_MemHeap, ctx->trackTable, "Class.cpp", 0xEB);
        ctx->trackTable = NULL;
    }
    if (ctx->bankFile) {
        File_Close(ctx->bankFile);
        ctx->bankFile = NULL;
    }
    ctx->trackCount = 0;
    ctx->curTrack = -1;
    ctx->nextTrack = -1;
}
```

### 4.4 `Music_PlayTrack` / `Music_StopOrReset`
```c
/* Acesso ao engine global e voz */
extern void* g_SoundEngine; /* DAT_00448360 */
#define GET_VOICE(ctx) (*(DSVoice**)((char*)g_SoundEngine + 0xC + (ctx)->voiceIndex * 8))

void Music_StopOrReset(MusicContext* ctx)
{
    if (!g_SoundEngine || !ctx->bankFile || ctx->curTrack == -1) return;

    DSVoice* voice = GET_VOICE(ctx);
    voice->vtbl[0x48/4](voice);                 /* Stop */
    voice->vtbl[0x34/4](voice, 0);              /* SetCurrentPosition(0) */
    ResetEvent(ctx->hEventStop);
    ResetEvent(ctx->hEventBuf0);
    ResetEvent(ctx->hEventBuf1);
    ctx->curTrack = -1;
    ctx->nextTrack = -1;
    ctx->fileCursor = 0xFFFD4EF0;               /* Sentinela "invalid" */
    ctx->chunkConsumed = 0;
}

void Music_PlayTrack(MusicContext* ctx, int trackIdx)
{
    if (!g_SoundEngine || !ctx->bankFile || ctx->trackCount == 0) return;

    Music_StopOrReset(ctx);

    if (trackIdx >= (int)ctx->trackCount) trackIdx = ctx->trackCount - 1;

    ctx->curTrack = trackIdx;
    ctx->nextTrack = trackIdx;                  /* Loop na mesma faixa por default */
    ctx->fileCursor = 0xFFFD4EF0;               /* Força reload no 1º Feed */
    ctx->chunkConsumed = 0;

    DSVoice* voice = GET_VOICE(ctx);
    /* Seek no arquivo p/ início da faixa */
    File_Seek(ctx->bankFile, ctx->trackTable[trackIdx].offset, SEEK_SET);

    /* Primeiro buffer */
    Music_FeedBuffer(ctx, NULL);

    /* Config volume/pan do engine */
    int vol = *(int*)((char*)g_SoundEngine + 0x1AC + ctx->volIndex * 4);
    voice->vtbl[0x3C/4](voice, vol);            /* SetVolume */
    voice->vtbl[0x40/4](voice, 0);              /* SetPan (center) */

    /* Play com flags: 0 = normal, 1 = loop? (original passa 0 p/ Play, trata loop manual) */
    HRESULT hr = voice->vtbl[0x30/4](voice, 0, 0, 1);
    if (hr == 0x88780096) { /* DSERR_BUFFERLOST (inferência: -0x7787FF6A) */
        voice->vtbl[0x50/4](voice);             /* Restore */
        voice->vtbl[0x30/4](voice, 0, 0, 1);    /* Retry Play */
    }
}
```

### 4.5 `Music_FeedBuffer` (Core do Streaming)
```c
/* Lock/Unlock buffer DirectSound (wrapper p/ vtbl[0x4C]) */
static HRESULT DS_LockBuffer(DSVoice* v, void* buf, DWORD len,
                             void** ptr1, DWORD* len1, void** ptr2, DWORD* len2)
{
    /* FUN_00435bc0: engine, voiceIdx, buf, len, &ptr1, &len1, &ptr2, &len2 */
    return ((HRESULT(*)(void*,int,void*,DWORD,void**,DWORD*,void**,DWORD*))
            FUN_00435bc0)(g_SoundEngine, ctx->voiceIndex, buf, len, ptr1, len1, ptr2, len2);
}

void Music_FeedBuffer(MusicContext* ctx, char* dstBuf) /* dstBuf ignorado, usa DS lock */
{
    if (ctx->curTrack == -1) return;

    TrackEntry* trk = &ctx->trackTable[ctx->curTrack];
    uint32_t trackEnd = trk->offset + trk->size;

    /* Caso 1: cursor ainda dentro da faixa atual */
    if (ctx->fileCursor < trackEnd) {
        ctx->fileCursor += STREAM_CHUNK_SIZE;
    }
    /* Caso 2: fim da faixa -> avança p/ nextTrack */
    else {
        uint32_t overrun = ctx->fileCursor - trackEnd;
        ctx->fileCursor = overrun;                /* Cursor relativo no início da próxima */
        ctx->curTrack = ctx->nextTrack;

        if (ctx->curTrack == -1) {                /* Fim de playlist */
            DSVoice* voice = GET_VOICE(ctx);
            voice->vtbl[0x48/4](voice);           /* Stop */
            voice->vtbl[0x34/4](voice, 0);
            return;
        }
    }

    /* Prepara buffer DirectSound */
    void *ptr1, *ptr2; DWORD len1, len2;
    HRESULT hr = DS_LockBuffer(GET_VOICE(ctx), NULL, STREAM_CHUNK_SIZE, &ptr1, &len1, &ptr2, &len2);
    if (FAILED(hr)) return;

    char* writePtr = ptr1;

    if (ctx->nextTrack == -1) {                   /* Modo silêncio (fim) */
        memset(writePtr, 0, STREAM_CHUNK_SIZE);
    }
    else if (ctx->chunkConsumed + STREAM_CHUNK_SIZE > trk->size) {
        /* Split: fim da faixa atual + início da próxima */
        uint32_t remain = trk->size - ctx->chunkConsumed;
        File_Read(writePtr, 1, remain, ctx->bankFile);
        ctx->chunkConsumed = STREAM_CHUNK_SIZE - remain;

        /* Seek p/ próxima faixa */
        File_Seek(ctx->bankFile, ctx->trackTable[ctx->nextTrack].offset, SEEK_SET);
        ctx->curTrack = ctx->nextTrack;
        trk = &ctx->trackTable[ctx->curTrack];

        if (ctx->nextTrack == -1) {               /* Próxima é fim -> zera resto */
            memset(writePtr + remain, 0, STREAM_CHUNK_SIZE - remain);
        } else {
            File_Read(writePtr + remain, 1, STREAM_CHUNK_SIZE - remain, ctx->bankFile);
            ctx->chunkConsumed = STREAM_CHUNK_SIZE - remain;
        }
    }
    else {
        /* Leitura contígua dentro da faixa */
        File_Read(writePtr, 1, STREAM_CHUNK_SIZE, ctx->bankFile);
        ctx->chunkConsumed += STREAM_CHUNK_SIZE;
    }

    /* Unlock & commit */
    GET_VOICE(ctx)->vtbl[0x4C/4](GET_VOICE(ctx), ptr1, len1, ptr2, len2);
}
```

### 4.6 Thread de Streaming
```c
/* src/sound/music_thread.c */
DWORD WINAPI SoundThreadProc(LPVOID arg)
{
    MusicContext* ctx = arg;
    HANDLE events[3] = { ctx->hEventStop, ctx->hEventBuf0, ctx->hEventBuf1 };

    while (WaitForMultipleObjects(3, events, FALSE, INFINITE) != WAIT_OBJECT_0) {
        if (WaitForSingleObject(ctx->hEventBuf0, 0) == WAIT_OBJECT_0) {
            ResetEvent(ctx->hEventBuf0);
            Music_FeedBuffer(ctx, (char*)0x2B110); /* Tag dummy p/ buffer 0 */
        }
        if (WaitForSingleObject(ctx->hEventBuf1, 0) == WAIT_OBJECT_0) {
            ResetEvent(ctx->hEventBuf1);
            Music_FeedBuffer(ctx, NULL);           /* Buffer 1 */
        }
    }
    ResetEvent(ctx->hEventStop);
    ctx->threadActive = 0;
    return 0;
}

bool Music_StartThread(MusicContext* ctx)
{
    ctx->hEventStop = CreateEvent(NULL, TRUE, FALSE, NULL);
    ctx->hEventBuf0 = CreateEvent(NULL, FALSE, FALSE, NULL);
    ctx->hEventBuf1 = CreateEvent(NULL, FALSE, FALSE, NULL);
    if (!ctx->hEventStop || !ctx->hEventBuf0 || !ctx->hEventBuf1) return false;

    ctx->threadActive = 1;
    HANDLE h = CreateThread(NULL, 0, SoundThreadProc, ctx, 0, NULL);
    if (!h) { ctx->threadActive = 0; return false; }
    CloseHandle(h);
    return true;
}
```

### 4.7 Stubs p/ Funções Truncadas (Integração Mínima)
```c
/* src/sound/engine.c */
void SoundEngine_ProcessCommands(void) { /* TODO: consumir fila de comandos */ }
void SoundEngine_UpdateMusic(void)     { /* TODO: fade, transição, retrigger */ }

/* src/game/clock.c */
void GameClock_Update(void)
{
    static DWORD last = 0;
    DWORD now = timeGetTime();
    if (now - last >= 16) { /* ~60Hz */
        SoundEngine_UpdateMusic();
        last = now;
    }
}
```

---

## 5. Riscos & Inferências (Marcados)

| Item | Risco / Inferência | Mitigação |
|---|---|---|
| `0xFFFD4EF0` sentinela | **(inferência)** Valor mágico p/ "cursor inválido / force reload". Pode ser `0xFFFFFFFF - 0x2B110`. | Manter constante nomeada `MUSIC_CURSOR_INVALID`. |
| `-0x7787FF6A` (DSERR_BUFFERLOST) | **(inferência)** HRESULT `0x88780096` = `DSERR_BUFFERLOST`. Código original compara com negativo. | Usar `FAILED(hr)` e checar `hr == DSERR_BUFFERLOST` via `dsound.h`. |
| `FUN_00435bc0` assinatura | **(inferência)** Wrapper de `IDirectSoundBuffer8::Lock`. Parâmetros deduzidos do uso. | Validar contra SDK DirectSound 8; ajustar se `dwFlags` necessário. |
| `DAT_00448360` layout | **(inferência)** `+0xC` = array de `DSVoice*` (stride 8). `+0x1AC` = volume table (stride 4). | Reversar `SoundEngine_Init` p/ confirmar layout. |
| `Music_GetState` | **(inferência)** Apenas loga; não retorna estado real. | Substituir por `Music_GetStatus(ctx, ...)` real se necessário. |
| `SoundEngine_ProcessCommands` / `UpdateMusic` | **Truncado** — lógica de fila e crossfade ausente. | Priorizar reversão completa desses corpos no `clean-03.c`. |
| `File_Seek` (`FUN_00438925`) | **(inferência)** Retorna `int` (sucesso), não `long`. | Wrapper retorna `bool`; internamente `fseek` + `ftell`. |
| Alinhamento `TrackEntry` | **(inferência)** 8 bytes (offset+size). Header lê `trackCount` (4 bytes) + array. | Verificar se header tem mais campos (versão, flags). |
| Thread safety | `Music_FeedBuffer` chamado de thread DS e game thread (via `PlayTrack`). | Proteger `ctx->curTrack/nextTrack/fileCursor` com `CRITICAL_SECTION` ou atomic. |
| `Mem_Alloc` heap context | **(inferência)** `&DAT_00449350` passado como 1º arg. | Unificar em `Mem_Alloc(size, file, line)` global. |

---

## 6. Próximos Passos Concretos

1.  **Criar `src/sound/music.h/.c`** com structs e funções acima.
2.  **Implementar `src/dat/file.c`** (`File_Open/Read/Seek/Tell/Close`) sobre Win32.
3.  **Reversar `SoundEngine_Init`** p/ confirmar layout de `g_SoundEngine` e vtable offsets.
4.  **Completar `SoundEngine_ProcessCommands` / `UpdateMusic`** a partir do `clean-03.c` completo.
5.  **Integrar thread** no `main.c` init: `Music_StartThread(&g_MusicCtx)`.
6.  **Testar loop**: `Music_PlayTrack(&g_MusicCtx, 0)` → deve tocar e loopar indefinidamente.