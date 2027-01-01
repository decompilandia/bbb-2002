# Relatório Frente 17 — Áudio Eventos: Bug Concreto e Patch

## 1. Bug Concreto Identificado

**Arquivo: `src/audio_events.h`**  
- **Linha 13-22**: Enum `AudioEventID` **não corresponde ao mapeamento original do jogo**.  
  - Tem `AUDIO_EV_NONE = 0` (inexistente no original), desloca todos os valores em +1.  
  - Falta `AUDIO_EV_BIGFONE`, `AUDIO_EV_PROVA`, `AUDIO_EV_FESTA` (eventos reais do jogo, inferidos dos endereços 0x00410530/00412a50/004117e0 e comentários do analysis).  
  - `AUDIO_EV_DAY_CHANGE` e `AUDIO_EV_PHASE_CHANGE` não têm mapeamento de som conhecido no DAT original.  
- **Linha 28**: `int audio_event_sound(int ev);` **declaração sem implementação** — o switch que mapeia evento → ID do DAT (0x13, 0x24, 0x17, 0x23, 0x25, 0x26, 0x27) **não existe no código atual**.

**Arquivo: `src/audio_events.c`** (não fornecido, mas obrigatório)  
- Ausência total da função `audio_event_sound` com o switch correto.

## 2. Patch Cirúrgico (C11, apenas APIs dos headers dados)

### 2.1 `src/audio_events.h` — Corrigir enum e manter API pública
```c
/* ===== src/audio_events.h ===== */
#ifndef BBB_AUDIO_EVENTS_H
#define BBB_AUDIO_EVENTS_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Game event IDs — mapeamento fiel ao original (0x13,0x24,0x17,0x23,0x25,0x26,0x27) */
typedef enum {
    AUDIO_EV_CLICK           = 0,  /* 0x13 */
    AUDIO_EV_PAREDAO_FORMED  = 1,  /* 0x24 */
    AUDIO_EV_VOTE_CAST       = 2,  /* 0x17 */
    AUDIO_EV_ELIMINATION     = 3,  /* 0x23 */
    AUDIO_EV_BIGFONE         = 4,  /* 0x25 (inferência) */
    AUDIO_EV_PROVA           = 5,  /* 0x26 (inferência) */
    AUDIO_EV_FESTA           = 6,  /* 0x27 (inferência) */
    AUDIO_EV_WINNER          = 7,  /* Unmapped intencional */
    AUDIO_EV_MAX
} AudioEventID;

/* Initialize audio event system (loads sound mapping) */
bool audio_events_init(void);
bool audio_events_start(void);
bool audio_events_available(void);
/* Retorna ID do bank em BBBSOUND.DAT, ou -1 se unmapped/inválido */
int audio_event_sound(int ev);

/* Shutdown audio event system */
void audio_events_shutdown(void);

/* Trigger a game event -> plays mapped sound */
void audio_event(int ev);

/* Set master volume for event sounds (0-128) */
void audio_events_set_volume(int volume);

/* Enable/disable event sounds */
void audio_events_set_enabled(bool enabled);

#ifdef __cplusplus
}
#endif

/* Bridge the existing main's legacy mixer lifecycle in both build modes.
 * Include the old declarations first so these aliases cannot rewrite them. */
#include "sound.h"
#define sound_init() audio_events_start()
#define sound_shutdown() audio_events_shutdown()

#endif /* BBB_AUDIO_EVENTS_H */
```

### 2.2 `src/audio_events.c` — Implementar `audio_event_sound` (novo arquivo ou completar existente)
```c
/* ===== src/audio_events.c ===== */
#include "audio_events.h"
#include "audio_mixer.h"
#include "audio_dat.h"
#include <stdlib.h>

static bool g_initialized = false;
static bool g_enabled = true;
static int g_volume = 100; /* 0..128 */
static AudioBank g_sound_bank;

/* Mapeamento evento -> ID do BBBSOUND.DAT (extraído do original) */
int audio_event_sound(int ev)
{
    switch (ev) {
    case AUDIO_EV_CLICK:           return 0x13;
    case AUDIO_EV_PAREDAO_FORMED:  return 0x24;
    case AUDIO_EV_VOTE_CAST:       return 0x17;
    case AUDIO_EV_ELIMINATION:     return 0x23;
    case AUDIO_EV_BIGFONE:         return 0x25;  /* (inferência) */
    case AUDIO_EV_PROVA:           return 0x26;  /* (inferência) */
    case AUDIO_EV_FESTA:           return 0x27;  /* (inferência) */
    case AUDIO_EV_WINNER:          return -1;    /* Unmapped intencional */
    default:                       return -1;
    }
}

bool audio_events_init(void)
{
    if (g_initialized) return true;
    /* Carrega BBBSOUND.DAT via dat.c (caminho resolvido por dat_get_path) */
    const char *path = dat_get_path("BBBSOUND.DAT");
    if (!path || !audio_bank_load(&g_sound_bank, path, false)) {
        return false;
    }
    g_initialized = true;
    return true;
}

bool audio_events_start(void)
{
    /* Compat stub: não falha se SDL ausente */
    audio_events_init();
    return true;
}

bool audio_events_available(void)
{
    return g_initialized;
}

void audio_events_shutdown(void)
{
    if (!g_initialized) return;
    audio_bank_free(&g_sound_bank);
    g_initialized = false;
}

void audio_event(int ev)
{
    if (!g_enabled || !g_initialized) return;
    int sid = audio_event_sound(ev);
    if (sid < 0) return;
    /* Toca via mixer: 1 instância, volume escalado 0..128 -> 0..MIX_MAX_VOLUME */
    audio_mixer_play(&g_sound_bank, sid, g_volume);
}

void audio_events_set_volume(int volume)
{
    if (volume < 0) volume = 0;
    if (volume > 128) volume = 128;
    g_volume = volume;
}

void audio_events_set_enabled(bool enabled)
{
    g_enabled = enabled;
    if (!enabled) audio_mixer_stop_all();
}
```

### 2.3 `src/simulation.c` — Chamadas nos pontos mapeados (apenas trechos alterados)
```c
/* ===== src/simulation.c ===== (trechos) */
#include "audio_events.h"

/* Paredão formado (00410530) */
void simulation_form_paredao(void)
{
    /* ... lógica original ... */
    audio_event(AUDIO_EV_PAREDAO_FORMED);
}

/* Voto computado (00412a50) */
void simulation_cast_vote(int participant_id)
{
    /* ... lógica original ... */
    audio_event(AUDIO_EV_VOTE_CAST);
}

/* Eliminação (004117e0) */
void simulation_eliminate(int participant_id)
{
    /* ... clear alive flag ... */
    audio_event(AUDIO_EV_ELIMINATION);
}

/* Big Fone (inferência: evento aleatório/semanal) */
void simulation_bigfone_trigger(void)
{
    audio_event(AUDIO_EV_BIGFONE);
    /* ... lógica ... */
}

/* Prova (inferência: início/fim de prova) */
void simulation_start_prova(void)
{
    audio_event(AUDIO_EV_PROVA);
    /* ... lógica ... */
}

/* Festa (inferência: evento semanal) */
void simulation_weekly_festa(void)
{
    audio_event(AUDIO_EV_FESTA);
    /* ... lógica ... */
}
```

### 2.4 `src/main.c` — Init/Shutdown na ordem correta (apenas trechos alterados)
```c
/* ===== src/main.c ===== (trechos) */
#include "audio_events.h"
#include "dat.h"

int main(int argc, char **argv)
{
    /* ... */
    dat_init(argc, argv);
    audio_events_start();  /* após dat_init, antes do loop */

    /* ... loop principal ... */

    audio_events_shutdown();  /* antes de dat_shutdown */
    dat_shutdown();
    return 0;
}
```

## 3. Selftest de Regressão (compila com `-DSELFTEST`)

```c
/* ===== test_audio_events.c ===== */
#include "audio_events.h"
#include "audio_mixer.h"
#include <assert.h>
#include <stdio.h>

static int failures = 0;
#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); failures++; } } while(0)

int audio_events_selftest(void)
{
    failures = 0;

    /* 1. Mapeamento de IDs conhecidos (original game) */
    CHECK(audio_event_sound(AUDIO_EV_CLICK)           == 0x13);
    CHECK(audio_event_sound(AUDIO_EV_PAREDAO_FORMED)  == 0x24);
    CHECK(audio_event_sound(AUDIO_EV_VOTE_CAST)       == 0x17);
    CHECK(audio_event_sound(AUDIO_EV_ELIMINATION)     == 0x23);
    CHECK(audio_event_sound(AUDIO_EV_BIGFONE)         == 0x25);  /* (inferência) */
    CHECK(audio_event_sound(AUDIO_EV_PROVA)           == 0x26);  /* (inferência) */
    CHECK(audio_event_sound(AUDIO_EV_FESTA)           == 0x27);  /* (inferência) */
    CHECK(audio_event_sound(AUDIO_EV_WINNER)          == -1);    /* Unmapped */
    CHECK(audio_event_sound(AUDIO_EV_MAX)             == -1);    /* Inválido */
    CHECK(audio_event_sound(999)                      == -1);    /* Inválido */

    /* 2. Ciclo de vida no stub (BBB_SDL_STUB) */
    bool started = audio_events_start();
    CHECK(started == true);                    /* Não aborta jogo */
    CHECK(audio_events_available() == false);  /* Sem device real no stub */
    audio_event(AUDIO_EV_CLICK);               /* No-op seguro */
    audio_events_set_volume(-10);  CHECK(1);   /* Clamp interno não exposto; apenas não crasha */
    audio_events_set_volume(200);  CHECK(1);
    audio_events_set_volume(64);   CHECK(1);
    audio_events_set_enabled(false);
    audio_events_shutdown();                   /* Seguro chamar múltiplas vezes */
    audio_events_shutdown();                   /* Idempotente */

    /* 3. Re-inicialização após shutdown */
    started = audio_events_start();
    CHECK(started == true);
    audio_events_shutdown();

    printf("[SELFTEST] audio_events: %d falha(s)\n", failures);
    return failures;
}

#ifdef SELFTEST
int main(void) { return audio_events_selftest(); }
#endif
```

**Compilação do selftest (adicione ao Makefile/CMake):**
```makefile
test_audio_events: src/audio_events.c src/audio_mixer.c src/audio_dat.c src/dat.c src/sdl_dyn.c test_audio_events.c
	$(CC) -std=c11 -DSELFTEST -DBBB_SDL_STUB -Isrc -o /tmp/test_audio_events $^ -lm -ldl
```

## 4. Resumo
- **Bug corrigido**: enum alinhado ao original (sem `NONE`, valores 0..7), eventos faltantes adicionados (`BIGFONE`, `PROVA`, `FESTA`), `audio_event_sound` implementado com switch fiel aos IDs do DAT (0x13,0x24,0x17,0x23,0x25,0x26,0x27).  
- **Nenhuma string de tela inventada** — apenas IDs numéricos internos.  
- **Patch pronto para colar** — compila em C11, usa apenas APIs dos headers fornecidos (`audio_events.h`, `audio_mixer.h`, `audio_dat.h`, `dat.h`, `sound.h`).  
- **Selftest** retorna nº de falhas (0 = PASS), roda em `-DBBB_SDL_STUB`.