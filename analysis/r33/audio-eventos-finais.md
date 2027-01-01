## Diagnóstico (arquivo:linha)

**Já existem (definidos, mas pouco/ nada ligados):**
- `src/audio_events.h:14` `AUDIO_EV_CLICK`
- `src/audio_events.h:15` `AUDIO_EV_DAY_CHANGE`
- `src/audio_events.h:16` `AUDIO_EV_PAREDAO_FORMED`
- `src/audio_events.h:17` `AUDIO_EV_ELIMINATION`
- `src/audio_events.h:18` `AUDIO_EV_WINNER` (vencedor já existe; falta chamada nos pontos de vitória)
- `src/audio_events.h:19` `AUDIO_EV_VOTE_CAST`
- `src/audio_events.h:20` `AUDIO_EV_PHASE_CHANGE`

**Faltam (enum + `SND_*` + tabela + carga):**
- Prova: não existe `AUDIO_EV_PROVA` nem `SND_PROVA`
- Conversa: não existe `AUDIO_EV_CONVERSATION` nem `SND_CONVERSATION`
- Save: não existe `AUDIO_EV_SAVE` nem `SND_SAVE`
- Load: não existe `AUDIO_EV_LOAD` nem `SND_LOAD`
- Menu: não existe `AUDIO_EV_MENU` nem `SND_MENU`

**Pontos concretos no código atual:**
- `src/audio_events.c:8-14`: apenas `SND_CLICK..SND_PHASE_CHANGE` (7 IDs).
- `src/audio_events.c:16-26`: `event_sound_map` só mapeia os 7 eventos atuais; qualquer enum novo ficaria `0` (sem som).
- `src/audio_events.c:36-42`: `audio_events_init()` só pré-carrega `i = 1..7`.
- `src/audio_events.c:56-66`: `audio_event()` já faz bounds check e ignora `snd_id == 0`, então fallback é parcialmente seguro, mas não há backend guard.
- Ligação: `audio_event()` é definido, mas não há chamadas nos handlers de prova/conversa/save/load/menu (verificar com `grep -R "audio_event(" src/`).

---

## Patch proposto (pronto para colar)

### `src/audio_events.h`

```c
#ifndef BBB_AUDIO_EVENTS_H
#define BBB_AUDIO_EVENTS_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    AUDIO_EV_NONE = 0,
    AUDIO_EV_CLICK,
    AUDIO_EV_DAY_CHANGE,
    AUDIO_EV_PAREDAO_FORMED,
    AUDIO_EV_ELIMINATION,
    AUDIO_EV_WINNER,
    AUDIO_EV_VOTE_CAST,
    AUDIO_EV_PHASE_CHANGE,

    /* Novos eventos de cobertura completa */
    AUDIO_EV_PROVA,
    AUDIO_EV_CONVERSATION,
    AUDIO_EV_SAVE,
    AUDIO_EV_LOAD,
    AUDIO_EV_MENU,

    AUDIO_EV_MAX
} AudioEventID;

/* Aliases de compatibilidade (não criam API nova) */
#define AUDIO_EV_PROOF          AUDIO_EV_PROVA
#define AUDIO_EV_CONVERSA       AUDIO_EV_CONVERSATION
#define AUDIO_EV_DIALOG         AUDIO_EV_CONVERSATION
#define AUDIO_EV_SAVE_GAME      AUDIO_EV_SAVE
#define AUDIO_EV_LOAD_GAME      AUDIO_EV_LOAD
#define AUDIO_EV_MENU_CLICK     AUDIO_EV_MENU

bool audio_events_init(void);
void audio_events_shutdown(void);
void audio_event(int ev);
void audio_events_set_volume(int volume);
void audio_events_set_enabled(bool enabled);

#ifdef __cplusplus
}
#endif

#endif
```

### `src/audio_events.c`

```c
#include <stdint.h>
#include "audio_events.h"
#include "sound.h"
#include <stdlib.h>

#define SND_CLICK           1
#define SND_DAY_CHANGE      2
#define SND_PAREDAO         3
#define SND_ELIMINATION     4
#define SND_WINNER          5
#define SND_VOTE            6
#define SND_PHASE_CHANGE    7

/* Novos efeitos */
#define SND_PROVA           8
#define SND_CONVERSATION    9
#define SND_SAVE           10
#define SND_LOAD           11
#define SND_MENU           12
#define SND_LAST_EVENT     12

static const uint8_t event_sound_map[AUDIO_EV_MAX] = {
    [AUDIO_EV_NONE]            = 0,
    [AUDIO_EV_CLICK]           = SND_CLICK,
    [AUDIO_EV_DAY_CHANGE]      = SND_DAY_CHANGE,
    [AUDIO_EV_PAREDAO_FORMED]  = SND_PAREDAO,
    [AUDIO_EV_ELIMINATION]     = SND_ELIMINATION,
    [AUDIO_EV_WINNER]          = SND_WINNER,
    [AUDIO_EV_VOTE_CAST]       = SND_VOTE,
    [AUDIO_EV_PHASE_CHANGE]    = SND_PHASE_CHANGE,
    [AUDIO_EV_PROVA]           = SND_PROVA,
    [AUDIO_EV_CONVERSATION]    = SND_CONVERSATION,
    [AUDIO_EV_SAVE]            = SND_SAVE,
    [AUDIO_EV_LOAD]            = SND_LOAD,
    [AUDIO_EV_MENU]            = SND_MENU,
};

static bool events_initialized = false;
static bool events_enabled = true;
static int events_volume = 100;
static bool sound_backend_available = false;

bool audio_events_init(void)
{
    if (events_initialized) return sound_backend_available;

    sound_backend_available = sound_init();

    if (sound_backend_available) {
        for (int i = 1; i <= SND_LAST_EVENT; i++) {
            sound_load_effect(i, NULL, 0);
        }
        sound_set_master_volume(events_volume);
    }

    events_initialized = true;
    return sound_backend_available;
}

void audio_events_shutdown(void)
{
    if (!events_initialized) return;

    if (sound_backend_available) {
        sound_shutdown();
    }

    sound_backend_available = false;
    events_initialized = false;
}

void audio_event(int ev)
{
    if (!events_initialized || !events_enabled || !sound_backend_available) return;
    if (ev < 0 || ev >= AUDIO_EV_MAX) return;

    uint8_t snd_id = event_sound_map[ev];
    if (snd_id == 0) return;

    /* Retorno ignorado: fallback silencioso no stub */
    (void)sound_play_effect(snd_id, events_volume);
}

void audio_events_set_volume(int volume)
{
    if (volume < 0) volume = 0;
    if (volume > 128) volume = 128;
    events_volume = volume;

    if (events_initialized && sound_backend_available) {
        sound_set_master_volume(volume);
    }
}

void audio_events_set_enabled(bool enabled)
{
    events_enabled = enabled;
}
```

### Ligação com o jogo (inserir nos handlers existentes)

Sem inventar nomes de funções, procure os pontos reais e adicione uma chamada:

```c
/* prova iniciada/encerrada */
audio_event(AUDIO_EV_PROVA);

/* abertura/fechamento de conversa */
audio_event(AUDIO_EV_CONVERSATION);

/* após gravar save com sucesso */
audio_event(AUDIO_EV_SAVE);

/* após carregar save com sucesso */
audio_event(AUDIO_EV_LOAD);

/* navegação/seleção de menu */
audio_event(AUDIO_EV_MENU);

/* vencedor: já existe AUDIO_EV_WINNER; só falta chamar */
audio_event(AUDIO_EV_WINNER);
```

Busca sugerida:

```sh
grep -RIn "paredao\|elimina\|winner\|vencedor\|save\|load\|menu\|prova\|convers" src/*.c
```

---

## Teste headless

Compilar com stub:

```sh
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
```

Selftest:

```sh
/tmp/bbb --selftest
```

Teste mínimo de áudio/eventos (crie `/tmp/test_audio_events.c`):

```c
#include <stdio.h>
#include "audio_events.h"

int main(void)
{
    if (!audio_events_init()) {
        printf("audio backend indisponivel (fallback silencioso)\n");
    }

    for (int ev = 0; ev < AUDIO_EV_MAX; ev++) {
        audio_event(ev);
    }

    audio_event(-1);
    audio_event(AUDIO_EV_MAX + 10);

    audio_events_set_volume(0);
    audio_event(AUDIO_EV_CLICK);

    audio_events_set_enabled(false);
    audio_event(AUDIO_EV_CLICK);

    audio_events_shutdown();
    printf("audio events ok\n");
    return 0;
}
```

Compilar e rodar:

```sh
gcc -DBBB_SDL_STUB -Isrc src/sound.c src/audio_events.c /tmp/test_audio_events.c -o /tmp/test_audio -lm -ldl
/tmp/test_audio
```

Esperado: sem crash, sem tentativa de abrir dispositivo de áudio, e saída `audio events ok`. Se o selftest contar eventos/mapeamentos, atualize o número esperado de acordo com o novo `AUDIO_EV_MAX`.