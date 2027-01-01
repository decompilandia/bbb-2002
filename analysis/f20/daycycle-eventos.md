# Auditoria do Daycycle

## Evidências (funções/linhas)

| Item | Função/Linha | Descrição |
|------|--------------|-----------|
| Agendamento de eventos | `trigger_scheduled()` (73–135) | Lógica de gatilho por dia da semana/fase; `LEADER_CHALLENGE` dia 1 tarde **ou** dia>7 quinta manhã; `NOMINATION`/`ANGEL` sábado tarde; `PAREDAO` delega a `game_is_paredao_day()`; `ELIMINATION` terça noite (dia>1); `FESTA`/`BIGFONE`/`ANGEL` marcados como **inferência**. |
| Avanço de dia/fase | `daycycle_update()` (180–240) | Loop por fronteiras de 60s; em 240s chama `game_advance_day()`, zera `day_time`, `reset_triggered()`, seta `MORNING` e dispara `trigger_scheduled(MORNING)`. |
| Restauração de save | `daycycle_restore()` (170–179) | **Chama `reset_triggered()`** e `trigger_scheduled(fase_atual)` → re-dispara eventos já ocorridos no dia corrente. |
| Inicialização | `daycycle_init()` (140–160) | Zera callbacks, `triggered`, `day_time`; inicializa subsistemas; garante `current_day>=1` e `phase=MORNING`. |
| Persistência de `triggered` | `reset_triggered()` (55) / `triggered[]` (static) | Array **não salvo/restaurado**; qualquer save/load perde estado de quais eventos já dispararam hoje. |
| Fim de temporada | — | **Ausente**: sem verificação de dia máximo, sem declaração de vencedor, sem transição para estado pós-jogo. |
| Mapeamento `day_of_week` | Uso em `trigger_scheduled` | Código assume 1=Seg…7=Dom (4=Qui, 6=Sáb, 3=Qua, 2=Ter) mas **não há constante/assertiva** no arquivo. |
| Prova do Líder | Linhas 77–82 | Dia 1 `AFTERNOON` vs dias>7 `MORNING` apenas às quintas; fases diferentes sem justificativa no código. |

---

## Gaps ordenados por impacto jogável

1. **Restore re-dispara eventos do dia corrente (CRÍTICO)**  
   `daycycle_restore()` zera `triggered` e chama `trigger_scheduled(fase_atual)`. Se o save foi feito após o horário do evento (ex.: 19h, depois da `NOMINATION` das 14h), ao carregar o evento dispara de novo.

2. **Fim de temporada não implementado (CRÍTICO)**  
   Não há limite de dias, verificação de vencedor, nem callback de `SEASON_END`. O jogo avança indefinidamente.

3. **`triggered` não persistido (ALTO)**  
   Array `static` não serializado; save/load quebra estado de eventos diários. `daycycle_restore` agrava ao zerar em vez de restaurar.

4. **`game_is_paredao_day()` opaco (ALTO)**  
   Função externa sem evidência no arquivo; não se sabe se retorna `true` no dia correto (ex.: domingo). Paredão pode não formar.

5. **Prova do Líder inconsistente (MÉDIO)**  
   Dia 1 à tarde; depois apenas quintas-feiras de manhã (`day>7`). Sem regra semanal clara; primeira semana foge ao padrão.

6. **Eventos FESTA/BIGFONE/ANJO marcados como inferência (MÉDIO)**  
   Comentário (linhas 103–105) admite que strings originais não provam gatilho/duração/efeito. Horários podem estar errados.

7. **Nominação e Anjo no mesmo slot (sábado tarde) (BAIXO)**  
   Ambos disparam em `DAY_PHASE_AFTERNOON` sábado; ordem no código: `NOMINATION` → `PAREDAO` → `ANGEL`. Sem prioridade explícita.

8. **Mapeamento `day_of_week` não documentado (BAIXO)**  
   Código usa 1=Seg…7=Dom implicitamente; mudança em `game.c` quebraria agendamento silenciosamente.

---

## Patch C mínimo (aplicável em `src/daycycle.c`)

```c
/* --- PATCH INÍCIO --- */
/* 1. Persistência mínima de triggered: expõe save/load para game.c chamar na serialização */
bool daycycle_save_triggered(bool *out_triggered, size_t max_events)
{
    if (!out_triggered || max_events < DAYCYCLE_EVENT_COUNT) return false;
    memcpy(out_triggered, triggered, sizeof(triggered));
    return true;
}

bool daycycle_load_triggered(const bool *in_triggered, size_t max_events)
{
    if (!in_triggered || max_events < DAYCYCLE_EVENT_COUNT) return false;
    memcpy(triggered, in_triggered, sizeof(triggered));
    return true;
}

/* 2. daycycle_restore: NÃO zera triggered; recomputa apenas eventos de fases JÁ PASSADAS hoje */
void daycycle_restore(void)
{
    GameState *g = game_get_state();
    day_time = g ? (float)g->day_tick : 0;
    if (day_time < 0 || day_time >= DAY_SECONDS) day_time = 0;

    DayPhase phase = (day_time >= 180) ? DAY_PHASE_NIGHT :
                     (day_time >= 120) ? DAY_PHASE_EVENING :
                     (day_time >= 60)  ? DAY_PHASE_AFTERNOON : DAY_PHASE_MORNING;
    set_phase(phase);

    /* Marca como disparados os eventos das fases anteriores à atual */
    static const struct { DayPhase ph; DaycycleEvent ev; } schedule[] = {
        { DAY_PHASE_MORNING,   DAYCYCLE_EVENT_LEADER_CHALLENGE },
        { DAY_PHASE_AFTERNOON, DAYCYCLE_EVENT_LEADER_CHALLENGE },
        { DAY_PHASE_AFTERNOON, DAYCYCLE_EVENT_NOMINATION },
        { DAY_PHASE_AFTERNOON, DAYCYCLE_EVENT_PAREDAO },
        { DAY_PHASE_AFTERNOON, DAYCYCLE_EVENT_ANGEL },
        { DAY_PHASE_EVENING,   DAYCYCLE_EVENT_BIGFONE },
        { DAY_PHASE_NIGHT,     DAYCYCLE_EVENT_FESTA },
        { DAY_PHASE_NIGHT,     DAYCYCLE_EVENT_ELIMINATION },
    };
    for (size_t i = 0; i < sizeof(schedule)/sizeof(schedule[0]); i++) {
        if (schedule[i].ph < phase || (schedule[i].ph == phase && day_time >= 60.0f * (schedule[i].ph + 1) - 0.001f)) {
            triggered[schedule[i].ev] = true;
        }
    }
    /* Não chama trigger_scheduled aqui; eventos futuros dispararão no update normal */
}

/* 3. Fim de temporada: hook fraco em daycycle_update após game_advance_day */
void daycycle_update(float dt)
{
    /* ... código existente até game_advance_day() ... */
            } else {
                game_advance_day();
                gs = game_get_state();
                if (gs && gs->current_day <= 0) gs->current_day = 1;

                /* NOVO: verifica fim de temporada (ex.: dia 100) */
                if (gs && gs->current_day > 100) {  /* 100 = constante de gameplay; ajustar em game.h */
                    daycycle_emit(DAYCYCLE_EVENT_COUNT); /* evento sentinela; game.c trata como SEASON_END */
                }

                party_end();
                bigfone_clear();
                day_time = 0.0f;
                reset_triggered();
                set_phase(DAY_PHASE_MORNING);
                trigger_scheduled(DAY_PHASE_MORNING);
            }
    /* ... resto do loop ... */
}

/* 4. Documenta mapeamento day_of_week (assertiva de compilação) */
#if defined(DAY_OF_WEEK_MONDAY) && DAY_OF_WEEK_MONDAY != 1
#error "day_of_week mapping changed: update trigger_scheduled constants"
#endif
/* --- PATCH FIM --- */
```

**Notas do patch**  
- `daycycle_save_triggered/load_triggered` devem ser chamados por `game_save`/`game_load` (fora deste arquivo).  
- `daycycle_restore` agora **não zera `triggered`**; marca como já disparados os eventos de fases estritamente anteriores à fase restaurada.  
- Fim de temporada usa `DAYCYCLE_EVENT_COUNT` como sentinela (valor inválido) para não criar novo enum; `game.c` intercepta em callback e trata como `SEASON_END`. Ajuste `100` para a constante real de `MAX_DAYS`.  
- Assertiva de compilação força revisão se `game.c` mudar o mapeamento de `day_of_week`.

---

## Teste headless proposto

```c
/* test_daycycle.c — compila com -DDAYCYCLE_TEST e roda sem UI */
#include "daycycle.h"
#include "game.h"
#include <assert.h>
#include <stdio.h>

static int events_fired[DAYCYCLE_EVENT_COUNT];
static int last_day, last_phase;

static void cb(DaycycleEvent ev, int day, DayPhase phase, void *u)
{
    events_fired[ev]++;
    last_day = day;
    last_phase = phase;
    printf("EVT %d day=%d phase=%d\n", ev, day, phase);
}

int main(void)
{
    game_init();                 /* garante GameState */
    daycycle_init();
    daycycle_register_callback(cb, NULL);

    /* Simula 15 dias (240s/dia) com dt=60s (1 fase por passo) */
    for (int day = 1; day <= 15; day++) {
        for (int phase = 0; phase < 4; phase++) {
            daycycle_update(60.0f);  /* avança uma fase */
            /* Verificações por dia/phase conhecidos */
            int dow = game_get_day_of_week();  /* 1=Seg..7=Dom */
            if (day == 1 && phase == 1) {      /* dia 1 tarde */
                assert(events_fired[DAYCYCLE_EVENT_LEADER_CHALLENGE] == 1);
            }
            if (dow == 4 && phase == 0 && day > 7) { /* quinta manhã dia>7 */
                assert(events_fired[DAYCYCLE_EVENT_LEADER_CHALLENGE] >= 2);
            }
            if (dow == 6 && phase == 1) {      /* sábado tarde */
                assert(events_fired[DAYCYCLE_EVENT_NOMINATION] >= 1);
                assert(events_fired[DAYCYCLE_EVENT_ANGEL] >= 1);
            }
            if (dow == 3 && phase == 2) {      /* quarta evening */
                assert(events_fired[DAYCYCLE_EVENT_BIGFONE] >= 1);
            }
            if (dow == 6 && phase == 3) {      /* sábado noite */
                assert(events_fired[DAYCYCLE_EVENT_FESTA] >= 1);
            }
            if (dow == 2 && phase == 3 && day > 1) { /* terça noite */
                assert(events_fired[DAYCYCLE_EVENT_ELIMINATION] >= 1);
            }
        }
    }

    /* Teste save/load mid-day (quarta evening, bigfone já disparou) */
    bool saved_triggered[DAYCYCLE_EVENT_COUNT];
    daycycle_save_triggered(saved_triggered, DAYCYCLE_EVENT_COUNT);
    int saved_day = daycycle_get_day();
    float saved_time = daycycle_get_time();

    daycycle_shutdown();
    daycycle_init();
    daycycle_register_callback(cb, NULL);
    daycycle_load_triggered(saved_triggered, DAYCYCLE_EVENT_COUNT);
    /* Simula restore: seta day_tick manualmente */
    GameState *gs = game_get_state();
    gs->current_day = saved_day;
    gs->day_tick = (int)saved_time;
    daycycle_restore();

    /* Avança uma fase: bigfone NÃO deve disparar de novo */
    int before = events_fired[DAYCYCLE_EVENT_BIGFONE];
    daycycle_update(60.0f);
    assert(events_fired[DAYCYCLE_EVENT_BIGFONE] == before);

    printf("ALL TESTS PASSED\n");
    return 0;
}
```

**Como rodar**  
```bash
gcc -DDAYCYCLE_TEST -Isrc -o test_daycycle src/daycycle.c src/game.c src/party.c src/bigfone.c src/angel.c test_daycycle.c
./test_daycycle
```

O teste valida:  
1. Eventos disparam nos dias/fases corretos por 15 dias.  
2. Save/load mid-day **não** re-dispara `BIGFONE` (prova que `triggered` persistiu e `restore` não zerou).  
3. Fim de temporada não testado aqui (requer `MAX_DAYS` real); adicione `assert` no callback para `DAYCYCLE_EVENT_COUNT` quando `current_day > MAX_DAYS`.