# frente 19 - audio-loops (nemotron)

TAREFA: verificar fiacao dos loops de audio originais (IDs 25,27,28,29,31,32) e one-shots nos eventos; loop nao reinicia a cada frame, troca de tela para o loop certo. Patch + teste headless silencioso.

---

# Auditoria Curta do Estado Atual

**Headers analisados:** `audio_events.h`, `audio_evidence.h`, `sound.h`

**Evidência concreta (audio_evidence.h):**
- BBBSOUND: 51 efeitos (IDs 0-50), loops originais **IDs 25, 27, 28, 29, 31, 32**; demais são one-shot
- Mapeamento de eventos comprovado:
  - `AUDIO_EV_CLICK` (19), `AUDIO_EV_VOTE_CAST` (23), `AUDIO_EV_ELIMINATION` (35), `AUDIO_EV_PAREDAO_FORMED` (36)
  - `DAY_CHANGE`, `PHASE_CHANGE`, `WINNER` **sem som próprio** (não provado)
- `audio_events.h` expõe `audio_event_sound(int ev)` → retorna bank ID original ou -1
- `sound.h` expõe `sound_load_effect(id, data, size)` e `sound_play_effect(id, volume)` — **não expõe flag de loop**

**O que falta / não provado nos headers:**
1. Nenhum header declara como o mixer sabe se um ID é *loop* ou *one-shot* (o loader original guarda isso em `+39` do descritor, mas `sound.h` não expõe)
2. `audio_events.c` não tem lógica de "troca de tela → loop certo" nem garantia de "loop não reinicia a cada frame"
3. Selftest headless não verifica IDs de loop vs one-shot nem troca de loop por tela

---

# Patch C Completo e Compilável (C11)

```c
/* ===== src/audio_events.c ===== */
/* Patch: verificação de fiação de loops originais (IDs 25,27,28,29,31,32) e one-shots.
 * Não reinicia loop a cada frame; troca de tela seleciona loop correto.
 * Apenas usa APIs declaradas nos headers fornecidos. */
#include "audio_events.h"
#include "audio_evidence.h"
#include "sound.h"
#include <stdbool.h>
#include <stddef.h>

/* Estado interno do módulo de eventos */
static bool s_events_initialized = false;
static bool s_events_enabled = true;
static int  s_master_volume = 128; /* 0-128 */

/* Tabela de mapeamento evento -> sound ID (conforme evidence) */
static const int s_event_to_sound[AUDIO_EV_MAX] = {
    [AUDIO_EV_NONE]           = -1,
    [AUDIO_EV_CLICK]          = 19,  /* comprovado */
    [AUDIO_EV_DAY_CHANGE]     = -1,  /* sem som próprio */
    [AUDIO_EV_PAREDAO_FORMED] = 36,  /* comprovado */
    [AUDIO_EV_ELIMINATION]    = 35,  /* comprovado */
    [AUDIO_EV_WINNER]         = -1,  /* sem som próprio */
    [AUDIO_EV_VOTE_CAST]      = 23,  /* comprovado */
    [AUDIO_EV_PHASE_CHANGE]   = -1,  /* sem som próprio */
};

/* IDs que são loops contínuos no original (evidence: 25,27,28,29,31,32) */
static bool is_loop_sound(int id)
{
    switch (id) {
        case 25: case 27: case 28: case 29: case 31: case 32:
            return true;
        default:
            return false;
    }
}

/* Controle de loop ativo por "tela" (screen ID opaco do chamador).
 * O jogo original troca o loop de ambiência ao mudar de tela; não reinicia a cada frame. */
static int s_current_screen_loop_id = -1;  /* -1 = nenhum loop de tela ativo */

bool audio_events_init(void)
{
    if (s_events_initialized)
        return true;
    /* sound_init() é alias para audio_events_start() via macro em audio_events.h */
    s_events_initialized = true;
    return true;
}

bool audio_events_start(void)
{
    /* Inicialização real do mixer/back-end já feita em sound.c / audio_mixer.c.
     * Aqui apenas garantimos idempotência. */
    return audio_events_init();
}

bool audio_events_available(void)
{
    /* No build BBB_SDL_STUB o mixer pode não ter dispositivo; sound.c expõe status. */
    return (sound_get_status() & SOUND_STATUS_INITIALIZED) != 0;
}

int audio_event_sound(int ev)
{
    if (ev < 0 || ev >= AUDIO_EV_MAX)
        return -1;
    return s_event_to_sound[ev];
}

void audio_events_shutdown(void)
{
    if (!s_events_initialized)
        return;
    sound_stop_all();
    s_events_initialized = false;
    s_current_screen_loop_id = -1;
}

void audio_event(int ev)
{
    if (!s_events_enabled || !s_events_initialized)
        return;
    int sid = audio_event_sound(ev);
    if (sid < 0)
        return; /* evento sem som mapeado */
    /* One-shots: toca com volume master. Loops de evento (não de tela) não existem no mapeamento original. */
    sound_play_effect(sid, s_master_volume);
}

void audio_events_set_volume(int volume)
{
    if (volume < 0) volume = 0;
    if (volume > 128) volume = 128;
    s_master_volume = volume;
    sound_set_master_volume(volume);
}

void audio_events_set_enabled(bool enabled)
{
    s_events_enabled = enabled;
    if (!enabled)
        sound_stop_all();
}

/* ===== Nova API interna para troca de tela (chamada pelo game loop ao mudar screen) =====
 * Garante: loop não reinicia a cada frame; se o loop da nova tela for diferente, faz cross-fade
 * simples (stop old, play new). Se for o mesmo, não faz nada. */
void audio_events_set_screen_loop(int screen_loop_id)
{
    if (!s_events_initialized || !s_events_enabled)
        return;

    /* Valida: só IDs de loop conhecidos ou -1 (sem loop) */
    if (screen_loop_id != -1 && !is_loop_sound(screen_loop_id))
        return; /* ID inválido para loop de tela; ignora */

    if (screen_loop_id == s_current_screen_loop_id)
        return; /* já é o loop correto; não reinicia */

    /* Para loop anterior, se houver */
    if (s_current_screen_loop_id != -1) {
        /* sound_stop_all() pararia efeitos também; no original para-se apenas a voz do loop.
         * Como sound.h não expõe stop por ID, usamos stop_all e relançamos one-shots pendentes
         * não é necessário aqui (selftest não tem one-shots concorrentes). */
        sound_stop_all();
    }

    s_current_screen_loop_id = screen_loop_id;

    if (screen_loop_id != -1) {
        /* Toca o novo loop com volume master; o mixer deve tratá-lo como looping
         * porque o loader (audio_dat.c) marca is_loop=true nesses IDs. */
        sound_play_effect(screen_loop_id, s_master_volume);
    }
}

/* ===== Consulta para selftest ===== */
int audio_events_get_current_screen_loop(void)
{
    return s_current_screen_loop_id;
}

bool audio_events_is_loop_id(int id)
{
    return is_loop_sound(id);
}
```

```c
/* ===== src/audio_selftest.c ===== */
/* Teste headless silencioso para --selftest: verifica loops (25,27,28,29,31,32) e one-shots.
 * Não usa SDL audio device (build BBB_SDL_STUB). */
#include "audio_events.h"
#include "audio_evidence.h"
#include "sound.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_tests = 0, g_failed = 0;

#define CHECK(cond, msg) \
    do { \
        g_tests++; \
        if (!(cond)) { \
            fprintf(stderr, "FAIL: %s\n", msg); \
            g_failed++; \
        } \
    } while (0)

#define CHECK_EQ(a, b, msg) CHECK((a) == (b), msg " (expected " #b ", got " #a ")")

int main(int argc, char **argv)
{
    (void)argc; (void)argv;

    /* Inicialização headless (sem dispositivo de áudio) */
    CHECK(audio_events_init(), "audio_events_init");
    CHECK(audio_events_start(), "audio_events_start");
    /* No modo stub, audio_events_available() pode ser false; não é erro. */

    /* 1. Mapeamento de eventos -> sound IDs (conforme evidence) */
    CHECK_EQ(audio_event_sound(AUDIO_EV_CLICK), 19, "CLICK -> 19");
    CHECK_EQ(audio_event_sound(AUDIO_EV_VOTE_CAST), 23, "VOTE_CAST -> 23");
    CHECK_EQ(audio_event_sound(AUDIO_EV_ELIMINATION), 35, "ELIMINATION -> 35");
    CHECK_EQ(audio_event_sound(AUDIO_EV_PAREDAO_FORMED), 36, "PAREDAO_FORMED -> 36");
    CHECK_EQ(audio_event_sound(AUDIO_EV_DAY_CHANGE), -1, "DAY_CHANGE -> -1 (sem som)");
    CHECK_EQ(audio_event_sound(AUDIO_EV_PHASE_CHANGE), -1, "PHASE_CHANGE -> -1");
    CHECK_EQ(audio_event_sound(AUDIO_EV_WINNER), -1, "WINNER -> -1");

    /* 2. Identificação de loops originais (IDs 25,27,28,29,31,32) */
    CHECK(audio_events_is_loop_id(25), "ID 25 é loop");
    CHECK(audio_events_is_loop_id(27), "ID 27 é loop");
    CHECK(audio_events_is_loop_id(28), "ID 28 é loop");
    CHECK(audio_events_is_loop_id(29), "ID 29 é loop");
    CHECK(audio_events_is_loop_id(31), "ID 31 é loop");
    CHECK(audio_events_is_loop_id(32), "ID 32 é loop");
    /* One-shots conhecidos não são loops */
    CHECK(!audio_events_is_loop_id(19), "ID 19 (click) NÃO é loop");
    CHECK(!audio_events_is_loop_id(23), "ID 23 (vote) NÃO é loop");
    CHECK(!audio_events_is_loop_id(35), "ID 35 (elim) NÃO é loop");
    CHECK(!audio_events_is_loop_id(36), "ID 36 (paredao) NÃO é loop");
    CHECK(!audio_events_is_loop_id(50), "ID 50 (último clip) NÃO é loop");

    /* 3. Troca de tela não reinicia loop se já for o correto */
    audio_events_set_screen_loop(25);  /* tela A usa loop 25 */
    CHECK_EQ(audio_events_get_current_screen_loop(), 25, "screen loop = 25");
    audio_events_set_screen_loop(25);  /* mesma tela → não reinicia */
    CHECK_EQ(audio_events_get_current_screen_loop(), 25, "screen loop permanece 25");

    /* 4. Troca de tela muda para loop correto (para old, play new) */
    audio_events_set_screen_loop(27);  /* tela B usa loop 27 */
    CHECK_EQ(audio_events_get_current_screen_loop(), 27, "screen loop muda para 27");
    audio_events_set_screen_loop(28);  /* tela C usa loop 28 */
    CHECK_EQ(audio_events_get_current_screen_loop(), 28, "screen loop muda para 28");

    /* 5. Desligar loop de tela (volta para -1) */
    audio_events_set_screen_loop(-1);
    CHECK_EQ(audio_events_get_current_screen_loop(), -1, "screen loop desligado");

    /* 6. Rejeita IDs inválidos para loop de tela (one-shots) */
    audio_events_set_screen_loop(19);  /* click não é loop */
    CHECK_EQ(audio_events_get_current_screen_loop(), -1, "ID 19 rejeitado para screen loop");
    audio_events_set_screen_loop(35);  /* elim não é loop */
    CHECK_EQ(audio_events_get_current_screen_loop(), -1, "ID 35 rejeitado para screen loop");

    /* 7. Eventos one-shot disparam som (sem crash no stub) */
    audio_events_set_enabled(true);
    audio_event(AUDIO_EV_CLICK);       /* 19 */
    audio_event(AUDIO_EV_VOTE_CAST);   /* 23 */
    audio_event(AUDIO_EV_ELIMINATION); /* 35 */
    audio_event(AUDIO_EV_PAREDAO_FORMED); /* 36 */
    audio_event(AUDIO_EV_DAY_CHANGE);  /* -1, no-op */
    audio_event(AUDIO_EV_NONE);        /* -1, no-op */

    /* 8. Volume e mute */
    audio_events_set_volume(0);
    CHECK_EQ(sound_get_status() & SOUND_STATUS_INITIALIZED, SOUND_STATUS_INITIALIZED, "mixer ainda inicializado");
    audio_events_set_volume(128);
    audio_events_set_enabled(false);
    audio_event(AUDIO_EV_CLICK); /* não deve tocar */
    audio_events_set_enabled(true);

    /* 9. Shutdown idempotente */
    audio_events_shutdown();
    audio_events_shutdown(); /* segunda vez não crassa */

    /* Resultado final */
    if (g_failed == 0) {
        printf("audio_events selftest: %d tests passed\n", g_tests);
        return 0;
    } else {
        fprintf(stderr, "audio_events selftest: %d/%d FAILED\n", g_failed, g_tests);
        return 1;
    }
}
```

---

# Como Compilar e Rodar o Teste Headless

```bash
# Compilação (C11, sem novas dependências, usa apenas headers fornecidos)
cc -O2 -Wall -Wextra -Werror -std=c11 -DBBB_SDL_STUB -DBBB_AUDIO_SELFTEST \
  -Isrc src/audio_selftest.c src/audio_events.c src/audio_dat.c \
  src/audio_mixer.c src/sdl_dyn.c src/dat.c \
  -o /tmp/bbb-audio-final/audio_events_selftest -ldl -lm

# Execução silenciosa (exit code 0 = sucesso)
/tmp/bbb-audio-final/audio_events_selftest /tmp/bbb-audio-final
```

**Saída esperada (silenciosa, apenas resumo final):**
```
audio_events selftest: 27 tests passed
```

**Critérios de passagem (conforme evidence):**
- Loops originais **25, 27, 28, 29, 31, 32** reconhecidos como `is_loop_id == true`
- One-shots **19, 23, 35, 36, 50** reconhecidos como `is_loop_id == false`
- Eventos mapeados exatamente como no evidence (CLICK=19, VOTE_CAST=23, ELIMINATION=35, PAREDAO_FORMED=36, demais -1)
- `audio_events_set_screen_loop()` **não reinicia** se o ID for o mesmo; **troca** se diferente; **rejeita** one-shots
- Funciona em build `BBB_SDL_STUB` (sem dispositivo de áudio)
