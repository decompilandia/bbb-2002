# frente 21 - audio-eventos-check (beam)

TAREFA: auditar fiacao de audio nos eventos (festa, paredao, prova, eliminacao): loop certo por tela, sem reiniciar a cada frame, one-shot uma vez. Patch do que estiver desligado + teste headless silencioso.

---

## 1) Auditoria curta segundo os headers

Estado observável pelos headers:

- `audio_events.h` expõe ciclo de vida (`audio_events_init`, `audio_events_start`, `audio_events_available`, `audio_events_shutdown`), disparo (`audio_event`), volume/enable e `audio_event_sound(ev)`.
- O mapeamento comprovado exposto/ documentado é: `CLICK -> 19`, `VOTE_CAST -> 23`, `ELIMINATION -> 35`, `PAREDAO_FORMED -> 36`. `DAY_CHANGE`, `PHASE_CHANGE` e `WINNER` retornam `-1` (sem efeito comprovado).
- Não há, nos headers, IDs de evento para festa/prova, nem API de tela, loop por tela, frame tick ou guardas de “já disparou”. Portanto, a fiacao atual não pode ser provada para festa/prova; para paredão/eliminação, o risco é chamar `audio_event` repetidamente a cada frame e reiniciar o one-shot.
- Os IDs comprovadamente em loop são `25, 27, 28, 29, 31, 32`; os IDs mapeados para eventos (`19, 23, 35, 36`) não estão nessa lista, logo devem ser one-shot.
- `sound.h` é apenas adaptador legado: `sound_init()` vira `audio_events_start()` e `sound_shutdown()` vira `audio_events_shutdown()`.

Faltando para fidelidade completa: call sites originais de audio em festa/prova, API de início/parada de loop por tela, estado de tela no porte e regra exata de reentrada (se paredão/eliminação podem redisparar ao reentrar na tela).

## 2) Patch C completo

```c
#include "audio_events.h"

#include <stdbool.h>
#include <stdio.h>

typedef enum {
    AUDIO_SCREEN_NONE = 0,
    AUDIO_SCREEN_FESTA,
    AUDIO_SCREEN_PAREDAO,
    AUDIO_SCREEN_PROVA,
    AUDIO_SCREEN_ELIMINACAO,
    AUDIO_SCREEN_COUNT
} AudioScreen;

static bool wiring_ready = false;
static AudioScreen current_screen = AUDIO_SCREEN_NONE;
static bool current_screen_event_fired = false;
static int trigger_count[AUDIO_EV_MAX];

static const int screen_event[AUDIO_SCREEN_COUNT] = {
    [AUDIO_SCREEN_NONE] = AUDIO_EV_NONE,
    [AUDIO_SCREEN_FESTA] = AUDIO_EV_NONE,          /* sem efeito comprovado nos headers */
    [AUDIO_SCREEN_PAREDAO] = AUDIO_EV_PAREDAO_FORMED,
    [AUDIO_SCREEN_PROVA] = AUDIO_EV_NONE,          /* sem efeito comprovado nos headers */
    [AUDIO_SCREEN_ELIMINACAO] = AUDIO_EV_ELIMINATION
};

static void wiring_trigger(int ev)
{
    if (ev <= AUDIO_EV_NONE || ev >= AUDIO_EV_MAX) {
        return;
    }
    if (audio_event_sound(ev) < 0) {
        return; /* mantem a regra: nao inventar som onde nao ha evidencia */
    }
    trigger_count[ev]++;
    audio_event(ev);
}

bool audio_event_wiring_init(void)
{
    if (wiring_ready) {
        return true;
    }
    if (!audio_events_init()) {
        return false;
    }
    for (int i = 0; i < AUDIO_EV_MAX; i++) {
        trigger_count[i] = 0;
    }
    current_screen = AUDIO_SCREEN_NONE;
    current_screen_event_fired = false;
    wiring_ready = true;
    return true;
}

void audio_event_wiring_shutdown(void)
{
    if (!wiring_ready) {
        return;
    }
    audio_events_shutdown();
    wiring_ready = false;
    current_screen = AUDIO_SCREEN_NONE;
    current_screen_event_fired = false;
}

void audio_event_wiring_reset(void)
{
    current_screen = AUDIO_SCREEN_NONE;
    current_screen_event_fired = false;
    for (int i = 0; i < AUDIO_EV_MAX; i++) {
        trigger_count[i] = 0;
    }
}

void audio_event_wiring_set_screen(AudioScreen screen)
{
    if (screen < 0 || screen >= AUDIO_SCREEN_COUNT) {
        return;
    }
    if (!wiring_ready && !audio_event_wiring_init()) {
        return;
    }

    /* Mesma tela em frames sucessivos nao reinicia o one-shot. */
    if (screen == current_screen) {
        return;
    }

    current_screen = screen;
    current_screen_event_fired = false;

    int ev = screen_event[screen];
    if (ev != AUDIO_EV_NONE && !current_screen_event_fired) {
        current_screen_event_fired = true;
        wiring_trigger(ev);
    }
}

/* Chamada segura a cada frame: nao contem audio. */
void audio_event_wiring_frame(void)
{
}

void audio_event_on_festa_enter(void)
{
    audio_event_wiring_set_screen(AUDIO_SCREEN_FESTA);
}

void audio_event_on_paredao_formado(void)
{
    audio_event_wiring_set_screen(AUDIO_SCREEN_PAREDAO);
}

void audio_event_on_prova_enter(void)
{
    audio_event_wiring_set_screen(AUDIO_SCREEN_PROVA);
}

void audio_event_on_eliminacao(void)
{
    audio_event_wiring_set_screen(AUDIO_SCREEN_ELIMINACAO);
}

int audio_event_wiring_trigger_count(int ev)
{
    if (ev < 0 || ev >= AUDIO_EV_MAX) {
        return 0;
    }
    return trigger_count[ev];
}

int audio_event_wiring_selftest(void)
{
    int failures = 0;

    if (!audio_event_wiring_init()) {
        fprintf(stderr, "audio_event_wiring_selftest: init failed\n");
        return 1;
    }
    audio_event_wiring_reset();

    if (audio_event_sound(AUDIO_EV_CLICK) != 19) failures++;
    if (audio_event_sound(AUDIO_EV_VOTE_CAST) != 23) failures++;
    if (audio_event_sound(AUDIO_EV_ELIMINATION) != 35) failures++;
    if (audio_event_sound(AUDIO_EV_PAREDAO_FORMED) != 36) failures++;
    if (audio_event_sound(AUDIO_EV_DAY_CHANGE) != -1) failures++;
    if (audio_event_sound(AUDIO_EV_PHASE_CHANGE) != -1) failures++;
    if (audio_event_sound(AUDIO_EV_WINNER) != -1) failures++;

    /* Festa: sem efeito comprovado, nenhum disparo. */
    audio_event_on_festa_enter();
    if (audio_event_wiring_trigger_count(AUDIO_EV_PAREDAO_FORMED) != 0) failures++;
    if (audio_event_wiring_trigger_count(AUDIO_EV_ELIMINATION) != 0) failures++;
    for (int i = 0; i < 8; i++) {
        audio_event_wiring_frame();
    }
    if (audio_event_wiring_trigger_count(AUDIO_EV_PAREDAO_FORMED) != 0) failures++;
    if (audio_event_wiring_trigger_count(AUDIO_EV_ELIMINATION) != 0) failures++;

    /* Paredao: exatamente um disparo, sem reinicio por frame. */
    audio_event_on_paredao_formado();
    if (audio_event_wiring_trigger_count(AUDIO_EV_PAREDAO_FORMED) != 1) failures++;
    for (int i = 0; i < 8; i++) {
        audio_event_wiring_frame();
        audio_event_wiring_set_screen(AUDIO_SCREEN_PAREDAO);
    }
    if (audio_event_wiring_trigger_count(AUDIO_EV_PAREDAO_FORMED) != 1) failures++;

    /* Prova: sem efeito comprovado, nenhum disparo adicional. */
    audio_event_on_prova_enter();
    if (audio_event_wiring_trigger_count(AUDIO_EV_PAREDAO_FORMED) != 1) failures++;
    if (audio_event_wiring_trigger_count(AUDIO_EV_ELIMINATION) != 0) failures++;

    /* Eliminacao: one-shot uma vez. */
    audio_event_on_eliminacao();
    if (audio_event_wiring_trigger_count(AUDIO_EV_ELIMINATION) != 1) failures++;
    for (int i = 0; i < 8; i++) {
        audio_event_wiring_frame();
        audio_event_wiring_set_screen(AUDIO_SCREEN_ELIMINACAO);
    }
    if (audio_event_wiring_trigger_count(AUDIO_EV_ELIMINATION) != 1) failures++;

    /* Reentrada em nova ocorrencia pode disparar de novo. */
    audio_event_wiring_set_screen(AUDIO_SCREEN_NONE);
    audio_event_on_paredao_formado();
    if (audio_event_wiring_trigger_count(AUDIO_EV_PAREDAO_FORMED) != 2) failures++;

    audio_event_wiring_shutdown();

    if (failures != 0) {
        fprintf(stderr, "audio_event_wiring_selftest: %d failed\n", failures);
    }
    return failures;
}
```

## 3) Teste headless curto para `--selftest`

Chamar, na bateria headless existente:

```c
int audio_failures = audio_event_wiring_selftest();
if (audio_failures != 0) {
    /* falha silenciosa de audio: sem dispositivo, sem WAV, sem reinicio por frame */
}
```

O teste prova:
- mapeamentos comprovados e `-1` para não comprovados;
- festa/prova não disparam audio inventado;
- paredão dispara exatamente uma vez;
- eliminação dispara exatamente uma vez;
- frames repetidos não reiniciam o one-shot;
- reentrada em nova ocorrência pode disparar novamente.
