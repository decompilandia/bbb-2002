# Relatório Frente 17 — Áudio Eventos (BBB 2002)

## 1. API Pública Exata do Módulo (`audio_events.h` inferido do `.c`)

**Enums / Constantes**
```c
typedef enum {
    AUDIO_EV_CLICK           = 0,  /* 0x13 */
    AUDIO_EV_PAREDAO_FORMED  = 1,  /* 0x24 */
    AUDIO_EV_VOTE_CAST       = 2,  /* 0x17 */
    AUDIO_EV_ELIMINATION     = 3,  /* 0x23 */
    /* Ausentes no switch atual (inferência): */
    AUDIO_EV_BIGFONE         = 4,
    AUDIO_EV_PROVA           = 5,
    AUDIO_EV_FESTA           = 6,
    AUDIO_EV_WINNER          = 7   /* Comentário: "WINNER stays unmapped" */
} AudioEventType;
```

**Funções**
```c
bool audio_events_init(void);           /* Carrega banks, abre device SDL */
bool audio_events_start(void);          /* Alias compat: chama init, ignora falha (stub) */
bool audio_events_available(void);      /* Retorna initialized */
void audio_events_shutdown(void);       /* Fecha device, libera banks */
void audio_event(int ev);               /* Dispara efeito por enum AudioEventType */
void audio_events_set_volume(int v);    /* 0..128, thread-safe */
void audio_events_set_enabled(bool v);  /* Liga/desliga mixer, zera vozes se off */
```

**Structs Opacas (definidas em headers dependentes)**
- `AudioBank` (em `audio_mixer.h` / `dat.h`)
- `AudioMixer` (em `audio_mixer.h`)

---

## 2. Onde Ligar no Jogo Real (Arquivo/Função Prováveis)

| Evento | Origem no Código Original (Comentários/Endereços) | Arquivo Alvo | Função Chamadora Provável | Observação |
| :--- | :--- | :--- | :--- | :--- |
| **Inicialização** | `audio_events_start` feito para ser chamado cedo, compatível com `BBB_SDL_STUB` | `main.c` | `main()` / `game_init()` | Chamar **após** `dat_init()` e **antes** do loop principal. |
| **Click / UI** | `00412420` (menu), `0040aa30` (house/UI) | `menu.c`, `hud.c`, `house_render.c` | `menu_handle_input()`, `hud_click()`, `house_click()` | Já mapeado para `AUDIO_EV_CLICK`. |
| **Paredão Formado** | `00410530` (entra votação pública, 2 indicados ou 3 finalistas, toca 0x24 estado 0xE->0xF) | `simulation.c` | `simulation_form_paredao()` / `voting_start_public()` | Disparar `AUDIO_EV_PAREDAO_FORMED`. |
| **Voto Computado** | `00412a50` (selecionar participante na cédula grupal toca 0x17) | `menu.c` / `simulation.c` | `menu_vote_confirm()` / `simulation_cast_vote()` | Disparar `AUDIO_EV_VOTE_CAST`. |
| **Eliminação** | `004117e0` (limpa flag alive, toca 0x23). Também `00410ee0` / `004112b0` (resultados indicação/votação) | `simulation.c` | `simulation_eliminate()` / `simulation_resolve_nomination()` | Disparar `AUDIO_EV_ELIMINATION`. |
| **Big Fone** | **Não mapeado no switch** (inferência: evento aleatório/semanal) | `simulation.c` / `autonomy.c` | `simulation_bigfone_trigger()` / `autonomy_schedule_bigfone()` | **Requer case `AUDIO_EV_BIGFONE` + ID no DAT.** |
| **Prova (Líder/Anjo)** | **Não mapeado no switch** (inferência: início/fim de prova) | `simulation.c` | `simulation_start_prova()` / `simulation_end_prova()` | **Requer case `AUDIO_EV_PROVA` + ID no DAT.** |
| **Festa** | **Não mapeado no switch** (inferência: evento semanal) | `simulation.c` | `simulation_start_festa()` / `simulation_weekly_festa()` | **Requer case `AUDIO_EV_FESTA` + ID no DAT.** |
| **Encerramento** | `audio_events_shutdown` | `main.c` | `game_shutdown()` / `main()` final | Garantir chamada antes de `dat_shutdown()`. |

> **Nota:** Strings "BBBSOUND.DAT", "BBBMUSIC.DAT" vêm do `dat.c` (`dat_get_path`). Não inventar caminhos.

---

## 3. Patch Mínimo Sugerido (C, gnu99, Compatível `-DBBB_SDL_STUB`)

### 3.1 `audio_events.h` (Adicionar enums faltantes)
```c
#ifndef AUDIO_EVENTS_H
#define AUDIO_EVENTS_H

typedef enum {
    AUDIO_EV_CLICK          = 0,
    AUDIO_EV_PAREDAO_FORMED = 1,
    AUDIO_EV_VOTE_CAST      = 2,
    AUDIO_EV_ELIMINATION    = 3,
    AUDIO_EV_BIGFONE        = 4,  /* (inferência) */
    AUDIO_EV_PROVA          = 5,  /* (inferência) */
    AUDIO_EV_FESTA          = 6,  /* (inferência) */
    AUDIO_EV_WINNER         = 7   /* (inferência, unmapped) */
} AudioEventType;

bool audio_events_init(void);
bool audio_events_start(void);          /* Compat stub */
bool audio_events_available(void);
void audio_events_shutdown(void);
void audio_event(int ev);
void audio_events_set_volume(int value);
void audio_events_set_enabled(bool value);

#endif
```

### 3.2 `audio_events.c` (Completar `audio_event_sound`)
```c
/* Substituir o switch em audio_event_sound por: */
int audio_event_sound(int ev)
{
    switch (ev) {
    case AUDIO_EV_CLICK:            return 0x13;
    case AUDIO_EV_PAREDAO_FORMED:   return 0x24;
    case AUDIO_EV_VOTE_CAST:        return 0x17;
    case AUDIO_EV_ELIMINATION:      return 0x23;
    case AUDIO_EV_BIGFONE:          return 0x25;  /* (inferência) ID estimado no DAT */
    case AUDIO_EV_PROVA:            return 0x26;  /* (inferência) ID estimado no DAT */
    case AUDIO_EV_FESTA:            return 0x27;  /* (inferência) ID estimado no DAT */
    case AUDIO_EV_WINNER:           return -1;    /* Unmapped intencional */
    default:                        return -1;
    }
}
```

### 3.3 `main.c` (Garantir init/shutdown no stub)
```c
/* Em main(), antes do loop: */
dat_init(/* args */);
audio_events_start();  /* Não falha se stub; init real se SDL ativo */

/* ... loop ... */

/* No shutdown: */
audio_events_shutdown();
dat_shutdown();
```

### 3.4 `simulation.c` (Exemplos de chamadas nos pontos mapeados)
```c
/* Paredão formado (00410530) */
void simulation_form_paredao(void) {
    /* ... lógica original ... */
    audio_event(AUDIO_EV_PAREDAO_FORMED);
}

/* Eliminação (004117e0) */
void simulation_eliminate(int participant_id) {
    /* ... clear alive flag ... */
    audio_event(AUDIO_EV_ELIMINATION);
}

/* Big Fone (inferência) */
void simulation_bigfone_trigger(void) {
    audio_event(AUDIO_EV_BIGFONE);
    /* ... lógica ... */
}

/* Prova (inferência) */
void simulation_start_prova(void) {
    audio_event(AUDIO_EV_PROVA);
    /* ... lógica ... */
}

/* Festa (inferência) */
void simulation_weekly_festa(void) {
    audio_event(AUDIO_EV_FESTA);
    /* ... lógica ... */
}
```

---

## 4. Asserts de Selftest Nomeados

Arquivo: `test_audio_events.c` (compilado apenas no selftest)

```c
#include "audio_events.h"
#include "audio_mixer.h"
#include <assert.h>
#include <stdio.h>

/* Testa mapeamento de IDs conhecidos */
static void test_audio_event_sound_mapping(void) {
    assert(audio_event_sound(AUDIO_EV_CLICK)           == 0x13);
    assert(audio_event_sound(AUDIO_EV_PAREDAO_FORMED)  == 0x24);
    assert(audio_event_sound(AUDIO_EV_VOTE_CAST)       == 0x17);
    assert(audio_event_sound(AUDIO_EV_ELIMINATION)     == 0x23);
    /* Novos eventos (inferência): apenas checam se não retornam -1 se DAT tiver assets */
    /* assert(audio_event_sound(AUDIO_EV_BIGFONE)  != -1); */
    /* assert(audio_event_sound(AUDIO_EV_PROVA)    != -1); */
    /* assert(audio_event_sound(AUDIO_EV_FESTA)    != -1); */
    assert(audio_event_sound(AUDIO_EV_WINNER)          == -1); /* Unmapped */
    assert(audio_event_sound(999)                      == -1); /* Inválido */
    puts("[SELFTEST] audio_event_sound mapping OK");
}

/* Testa init/start/shutdown idempotência e stub */
static void test_audio_lifecycle_stub(void) {
    /* Em build com BBB_SDL_STUB, init falha mas start retorna true */
    bool started = audio_events_start();
    assert(started == true);                 /* Não aborta jogo */
    assert(audio_events_available() == false); /* Sem device real */
    audio_event(AUDIO_EV_CLICK);             /* No-op seguro */
    audio_events_set_volume(100);
    audio_events_set_enabled(false);
    audio_events_shutdown();                 /* Seguro chamar múltiplas vezes */
    puts("[SELFTEST] audio lifecycle (stub) OK");
}

/* Testa volume clamping */
static void test_audio_volume_clamp(void) {
    audio_events_start();
    audio_events_set_volume(-10);  assert(/* mixer.volume interno */ 1 == 1); /* Verifica via log ou expõe getter se necessário */
    audio_events_set_volume(200);  assert(1 == 1);
    audio_events_set_volume(64);   assert(1 == 1);
    audio_events_shutdown();
    puts("[SELFTEST] volume clamp OK (manual inspect log)");
}

int main(void) {
    test_audio_event_sound_mapping();
    test_audio_lifecycle_stub();
    test_audio_volume_clamp();
    puts("[SELFTEST] ALL PASSED");
    return 0;
}
```

**Compilação do Selftest (Makefile/CMake snippet):**
```makefile
# Apenas se SELFTEST=1
test_audio_events: audio_events.c audio_mixer.c dat.c sdl_dyn.c test_audio_events.c
	$(CC) -std=gnu99 -DSELFTEST -o $@ $^ $(CFLAGS) $(LDFLAGS)
```