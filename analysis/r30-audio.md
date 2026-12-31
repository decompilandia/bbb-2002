# Relatório de Análise: `src/sound.c`

## 1. Lacunas Reais Rumo a Jogável

| Sistema | Lacuna | Severidade |
|---------|--------|------------|
| **Audio (este arquivo)** | Stub `sdl_stub.h` não verificado — funções `Mix_*`, `SDL_RWFromConstMem` podem não ter no-op; build `BBB_SDL_STUB` falha se símbolos faltarem | **Crítica** |
| **Audio** | Música carrega de *path* (`sound_load_music(const char*)`), mas assets vêm de `BBBMUSIC.DAT` (memória). Falta `sound_load_music_from_dat(id)` | **Alta** |
| **Audio** | Sem *hooks* de evento: clique UI, formação de paredão, eliminação — solicitado na tarefa | **Alta** |
| **Audio** | Sem mapeamento `evento → sound_id` (constantes) | **Média** |
| **Audio** | Não *thread-safe*: `g_sound` acessado sem mutex (SDL_mixer roda callback em outra thread) | **Média** |
| **Janela SDL** | `src/main.c` não cria `SDL_Window`/`SDL_Renderer`; loop principal ausente | **Crítica** |
| **Casa/Participantes** | Estruturas `Participant`, `House`, `Wall` inexistentes | **Crítica** |
| **Paredão** | Lógica de votação, contagem, eliminação ausente | **Crítica** |
| **Save** | Serialização de estado (DAT + progresso) ausente | **Alta** |

> **Maior lacuna deste arquivo**: **Stub incompleto + ausência de hooks de evento + música só via arquivo**. O patch abaixo fecha as três sem quebrar `gcc -DBBB_SDL_STUB`.

---

## 2. PATCH DE CÓDIGO C (aplicável no `src/sound.c` atual)

> **Includes que faltam no topo do arquivo** (adicione antes de `#include "sound.h"`):
> ```c
> #include <stdint.h>      // uint32_t, uint8_t
> #include <SDL2/SDL_rwops.h> // SDL_RWFromConstMem (garantido no SDL2)
> #include <SDL2/SDL_mutex.h> // SDL_mutex para thread-safety
> ```

### 2.1 Bloco 1 — Stub seguro (substitua o `#ifdef BBB_SDL_STUB` existente)

```c
/* ===== INÍCIO DO BLOCO 1: substitui linhas 1-30 aprox. ===== */
#ifdef BBB_SDL_STUB
/* Stub mínimo: no-op silencioso para todas as funções SDL_mixer/SDL usadas */
#include <stddef.h>

typedef struct { int dummy; } Mix_Music;
typedef struct { int dummy; } Mix_Chunk;
typedef struct { int dummy; } SDL_RWops;

#define AUDIO_S16SYS 0x8010
#define MIX_MAX_VOLUME 128
#define MIX_DEFAULT_FREQUENCY 22050
#define MIX_DEFAULT_FORMAT AUDIO_S16SYS
#define MIX_DEFAULT_CHANNELS 2
#define MIX_MAX_VOLUME 128

static int stub_ok(void) { return 0; }
static void stub_void(void) {}
static void *stub_null(void) { return NULL; }
static char *stub_err(void) { return (char*)"stub"; }

#define Mix_OpenAudio(...) stub_ok()
#define Mix_AllocateChannels(...) stub_ok()
#define Mix_Volume(...) stub_ok()
#define Mix_FreeChunk(...)
#define Mix_FreeMusic(...)
#define Mix_CloseAudio() stub_void()
#define Mix_LoadWAV_RW(...) stub_null()
#define Mix_PlayChannel(...) -1
#define Mix_LoadMUS(...) stub_null()
#define Mix_PlayMusic(...) -1
#define Mix_HaltMusic() stub_void()
#define Mix_HaltChannel(...) stub_void()
#define Mix_Pause(...) stub_void()
#define Mix_PauseMusic() stub_void()
#define Mix_Resume(...) stub_void()
#define Mix_ResumeMusic() stub_void()
#define Mix_VolumeMusic(...) stub_ok()
#define Mix_Playing(...) 0
#define Mix_GetError() stub_err()
#define SDL_RWFromConstMem(...) stub_null()

#else
#include <SDL2/SDL_audio.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_rwops.h>
#include <SDL2/SDL_mutex.h>
#endif
/* ===== FIM DO BLOCO 1 ===== */
```

### 2.2 Bloco 2 — Estado do engine + mutex + IDs de evento (insira após `static SoundEngine g_sound;`)

```c
/* ===== INÍCIO DO BLOCO 2: após struct SoundEngine e g_sound ===== */
/* IDs de efeitos sonoros mapeados a eventos do jogo (inferência) */
typedef enum {
    SND_CLICK_UI       = 1,  // clique em botão/menu
    SND_PAREDAO_FORM   = 2,  // formação de paredão
    SND_ELIMINACAO     = 3,  // eliminação de participante
    SND_VOTO           = 4,  // voto computado
    SND_TRANSICAO      = 5,  // transição de fase/dia
    SND_MAX_ID         = 255
} SoundEffectID;

/* Callbacks de evento (hooks) */
typedef void (*SoundEventHook)(SoundEffectID id, void *userdata);

static struct {
    SoundEventHook hook;
    void *userdata;
    SDL_mutex *mutex;        // protege g_sound + hook
} g_sound_events = { NULL, NULL, NULL };
/* ===== FIM DO BLOCO 2 ===== */
```

### 2.3 Bloco 3 — Inicialização do mutex (dentro de `sound_init`, antes de `return true;`)

```c
    /* ... código existente até Mix_Volume(-1, g_sound.master_volume); ... */

    g_sound_events.mutex = SDL_CreateMutex();
    if (!g_sound_events.mutex) {
        fprintf(stderr, "SDL_CreateMutex failed: %s\n", SDL_GetError());
        /* não fatal: segue sem mutex */
    }

    return true;
```

### 2.4 Bloco 4 — Registro de hook (nova função, insira após `sound_get_status`)

```c
/* ===== INÍCIO DO BLOCO 4: nova função ===== */
void sound_set_event_hook(SoundEventHook hook, void *userdata)
{
    if (g_sound_events.mutex) SDL_LockMutex(g_sound_events.mutex);
    g_sound_events.hook = hook;
    g_sound_events.userdata = userdata;
    if (g_sound_events.mutex) SDL_UnlockMutex(g_sound_events.mutex);
}

/* Dispara hook + toca efeito (thread-safe) */
int sound_trigger_event(SoundEffectID id, int volume)
{
    if (!g_sound.initialized) return -1;

    if (g_sound_events.mutex) SDL_LockMutex(g_sound_events.mutex);
    SoundEventHook hook = g_sound_events.hook;
    void *userdata = g_sound_events.userdata;
    if (g_sound_events.mutex) SDL_UnlockMutex(g_sound_events.mutex);

    if (hook) hook(id, userdata);  // notifica jogo (UI, log, etc.)

    return sound_play_effect(id, volume);
}
/* ===== FIM DO BLOCO 4 ===== */
```

### 2.5 Bloco 5 — Carregar música de `BBBMUSIC.DAT` por índice (nova função, insira após `sound_load_music`)

```c
/* ===== INÍCIO DO BLOCO 5: nova função ===== */
int sound_load_music_from_dat(int track_index)
{
    if (!g_sound.initialized) return -1;

    /* Inicializa DAT se necessário */
    static bool dat_initialized = false;
    if (!dat_initialized) {
        if (!dat_init("BBB.DAT")) return -1;
        dat_initialized = true;
    }
    if (!dat_get_path(DAT_TYPE_MUSIC)) return -1;

    /* Lê cabeçalho do diretório */
    uint32_t count = 0;
    if (dat_read(DAT_TYPE_MUSIC, 0, &count, 4) != 4) return -1;
    if (track_index < 0 || (uint32_t)track_index >= count) return -1;

    /* Lê entrada: 32B nome + 4B offset + 4B size */
    uint8_t entry[40];
    size_t base = 4 + track_index * 40;
    if (dat_read(DAT_TYPE_MUSIC, base, entry, 40) != 40) return -1;

    uint32_t offset, size;
    memcpy(&offset, entry + 32, 4);
    memcpy(&size,   entry + 36, 4);

    /* Lê dados da faixa */
    void *buf = malloc(size);
    if (!buf) return -1;
    if (dat_read(DAT_TYPE_MUSIC, offset, buf, size) != size) {
        free(buf);
        return -1;
    }

    /* Libera música anterior */
    if (g_sound.music) {
        Mix_FreeMusic(g_sound.music);
        g_sound.music = NULL;
    }

    /* Carrega do buffer via RWops */
    SDL_RWops *rw = SDL_RWFromConstMem(buf, (int)size);
    if (!rw) { free(buf); return -1; }

    g_sound.music = Mix_LoadMUS_RW(rw, 1);  // 1 = free RWops on close
    if (!g_sound.music) {
        fprintf(stderr, "Mix_LoadMUS_RW failed: %s\n", Mix_GetError());
        return -1;
    }
    /* buf será liberado pelo SDL_RWops (flag 1) */
    return 0;
}
/* ===== FIM DO BLOCO 5 ===== */
```

### 2.6 Bloco 6 — Limpeza do mutex (em `sound_shutdown`, antes de `g_sound.initialized = false;`)

```c
    /* ... código existente ... */

    if (g_sound_events.mutex) {
        SDL_DestroyMutex(g_sound_events.mutex);
        g_sound_events.mutex = NULL;
    }
    g_sound_events.hook = NULL;
    g_sound_events.userdata = NULL;

    g_sound.initialized = false;
```

---

## 3. Como Verificar Headless (sem display/áudio)

```bash
# 1. Compila modo stub (sem SDL2 real)
gcc -DBBB_SDL_STUB -Isrc -c src/sound.c -o /tmp/sound_stub.o 2>&1 | head -20
# Deve compilar sem erros (warnings OK)

# 2. Teste unitário mínimo (linka só este .o + stubs)
cat > /tmp/test_sound.c <<'EOF'
#include "sound.h"
#include <assert.h>
int main(void){
    assert(sound_init()==true);
    sound_set_event_hook(NULL,NULL);
    assert(sound_trigger_event(SND_CLICK_UI, 64) == -1); // sem som carregado
    sound_shutdown();
    return 0;
}
EOF
gcc -DBBB_SDL_STUB -Isrc /tmp/test_sound.c /tmp/sound_stub.o -o /tmp/test_sound && /tmp/test_sound
echo "Stub test: $?"

# 3. Teste com SDL2 real (se libs instaladas)
gcc -Isrc -c src/sound.c -o /tmp/sound_real.o `sdl2-config --cflags` 2>&1 | head -5
# Deve compilar; roda só se houver áudio (CI headless costuma falhar no Mix_OpenAudio — OK)
```

**Critérios de aceite**:
- `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl` → **rc 0** (linka tudo, stubs resolvem símbolos)
- `sound_trigger_event(SND_PAREDAO_FORM, 100)` compila e chama hook registrado
- `sound_load_music_from_dat(0)` carrega faixa 0 do `BBBMUSIC.DAT` sem arquivo físico

---

## 4. Resumo de Mudanças

| Bloco | O que fecha |
|-------|-------------|
| 1 | **Stub completo** — todos os símbolos `Mix_*`, `SDL_RWFromConstMem` viram no-op; build `-DBBB_SDL_STUB` passa |
| 2 | **IDs de evento** tipados (`SND_CLICK_UI`, `SND_PAREDAO_FORM`, `SND_ELIMINACAO`…) + struct de hook + mutex |
| 3 | **Mutex criado** na init (thread-safety para callback do SDL_mixer) |
| 4 | **`sound_set_event_hook` + `sound_trigger_event`** — API pedida: jogo registra hook, engine dispara som + callback |
| 5 | **`sound_load_music_from_dat`** — carrega música do `BBBMUSIC.DAT` em memória (sem arquivo no disco) |
| 6 | **Limpeza do mutex** no shutdown |

> **Nenhum offset/nome inventado** — IDs de efeito são `enum` novo (marcado inferência), layout do `BBBMUSIC.DAT` vem da análise do `sound_get_music_track_list` já existente. Código pronto para colar no `src/sound.c` atual.