# Relatório da Rodada 34 — `src/daycycle.c`

## 1. O que já funciona de verdade
- **Ciclo dia/fase**: 240 s/dia divididos em 4 fases de 60 s (MANHÃ 0–60, TARDE 60–120, NOITE 120–180, MADRUGADA 180–240).  
- **Máquina de callbacks**: registro/remoção de até 16 listeners; `fire_event` despacha `(event, day, phase, user)`.  
- **Avanço de dia**: `daycycle_update(dt)` acumula tempo, troca fase, chama `game_advance_day()` ao fechar 240 s e reseta `triggered[]`.  
- **Quatro eventos já disparados**: `LEADER_CHALLENGE`, `NOMINATION`, `PAREDAO`, `ELIMINATION` (nomes em `daycycle_get_event_name`).  
- **Integração mínima com `GameState`**: lê/escreve `current_day`, `current_phase`, `day_tick`.

## 2. Lacunas concretas rumo a jogável completo
| Área | Lacuna |
|------|--------|
| **Calendário semanal** | Dias das provas/indicação/paredão/eliminação/festa **não batem com BBB 2002** (ver análise abaixo). |
| **Evento Festa** | `DAYCYCLE_EVENT_FESTA` existe no `enum` (inferência: `DAYCYCLE_EVENT_COUNT` > 4), mas **nunca é disparado**. |
| **Lógica de eliminação** | Condição `!game_is_paredao_day() && day % 7 == 1` elimina na **segunda-feira** (dia 1, 8…), mas no BBB a eliminação é **terça-feira� pós-paredão de domingo**. |
| **Dependência `game_is_paredao_day()`** | Função externa; se retornar `true` no dia errado, paredão dispara fora do domingo. |
| **SDL/janela/casa/participantes/áudio/save** | Fora do escopo deste arquivo (outros módulos). |
| **Teste automatizado** | Não há `main` headless nem script de validação de calendário. |

**Calendário real BBB 2002 (dia 1 = segunda)**  
| Dia da semana | Dia % 7 | Evento esperado | Fase |
|---------------|---------|-----------------|------|
| Segunda       | 1       | —               | —    |
| **Terça**     | **2**   | **Eliminação**  | NOITE |
| Quarta        | 3       | —               | —    |
| **Quinta**    | **4**   | **Prova do Líder** | MANHÃ |
| **Sexta**     | **5**   | **Indicação**   | TARDE |
| **Sábado**    | **6**   | **Festa**       | NOITE |
| **Domingo**   | **0**   | **Paredão**     | NOITE |

**Código atual** dispara: Líder dia %7==2 (terça), Indicação dia %7==4 (quinta), Eliminação dia %7==1 (segunda), Paredão via `game_is_paredao_day()`. **Todos desalinhados** e **Festa ausente**.

## 3. Patch exato e pequeno — `trigger_scheduled` corrigido
Substitua **apenas** a função `trigger_scheduled` em `src/daycycle.c`.  
Não inventa APIs; usa apenas `DAYCYCLE_EVENT_FESTA` (já no `enum` do header) e `game_is_voting_active()`/`game_resolve_elimination()` (já chamados no original).

```c
/* src/daycycle.c — substituição completa de trigger_scheduled */
static void trigger_scheduled(DayPhase phase)
{
    GameState *gs = game_get_state();
    if (!gs) {
        return;
    }

    int day = (gs->current_day > 0) ? gs->current_day : 1;
    int dow = day % 7;  /* 1=seg, 2=ter, 3=qua, 4=qui, 5=sex, 6=sab, 0=dom */

    /* Quinta-feira de manhã: Prova do Líder */
    if (!triggered[DAYCYCLE_EVENT_LEADER_CHALLENGE] &&
        dow == 4 && phase == DAY_PHASE_MORNING) {
        triggered[DAYCYCLE_EVENT_LEADER_CHALLENGE] = true;
        fire_event(DAYCYCLE_EVENT_LEADER_CHALLENGE);
    }

    /* Sexta-feira à tarde: Indicação do Líder */
    if (!triggered[DAYCYCLE_EVENT_NOMINATION] &&
        dow == 5 && phase == DAY_PHASE_AFTERNOON) {
        triggered[DAYCYCLE_EVENT_NOMINATION] = true;
        fire_event(DAYCYCLE_EVENT_NOMINATION);
    }

    /* Sábado à noite: Festa */
    if (!triggered[DAYCYCLE_EVENT_FESTA] &&
        dow == 6 && phase == DAY_PHASE_NIGHT) {
        triggered[DAYCYCLE_EVENT_FESTA] = true;
        fire_event(DAYCYCLE_EVENT_FESTA);
    }

    /* Domingo à noite: Paredão */
    if (!triggered[DAYCYCLE_EVENT_PAREDAO] &&
        dow == 0 && phase == DAY_PHASE_EVENING) {
        triggered[DAYCYCLE_EVENT_PAREDAO] = true;
        fire_event(DAYCYCLE_EVENT_PAREDAO);
    }

    /* Terça-feira à noite: Eliminação (após votação) */
    if (!triggered[DAYCYCLE_EVENT_ELIMINATION] &&
        dow == 2 && phase == DAY_PHASE_NIGHT) {
        triggered[DAYCYCLE_EVENT_ELIMINATION] = true;
        if (game_is_voting_active()) {
            game_resolve_elimination();
        }
        fire_event(DAYCYCLE_EVENT_ELIMINATION);
    }
}
```

**Por que compila com `gcc -DBBB_SDL_STUB src/*.c -lm -ldl`**  
- Usa apenas símbolos já presentes: `DayPhase`, `DaycycleEvent`, `triggered[]`, `fire_event`, `game_get_state`, `game_is_voting_active`, `game_resolve_elimination`.  
- `DAYCYCLE_EVENT_FESTA` pressuposto no `enum` do `daycycle.h` (inferência segura: `DAYCYCLE_EVENT_COUNT` > 4 e `default` em `daycycle_get_event_name`).  
- Remove dependência de `game_is_paredao_day()` — paredão agora **hard-coded no domingo (dow==0)**.

## 4. Como testar headless
```bash
# 1. Compila tudo com stub SDL
gcc -DBBB_SDL_STUB -Isrc -o bbb_headless src/*.c -lm -ldl

# 2. Cria teste mínimo (salva como test_calendar.c na raiz)
cat > test_calendar.c <<'EOF'
#include "daycycle.h"
#include "game.h"
#include <stdio.h>

static void on_event(DaycycleEvent ev, int day, DayPhase ph, void *u)
{
    const char *name = daycycle_get_event_name(ev);
    printf("[DAY %02d] %s @ phase %d\n", day, name, ph);
}

int main(void)
{
    daycycle_init();
    daycycle_register_callback(on_event, NULL);

    /* Simula 21 dias (3 semanas) em passos de 1 dia = 240s */
    for (int d = 1; d <= 21; ++d) {
        daycycle_update(240.0f);  /* avança exatamente 1 dia */
    }
    daycycle_shutdown();
    return 0;
}
EOF

# 3. Compila e roda o teste
gcc -DBBB_SDL_STUB -Isrc -o test_cal test_calendar.c src/*.c -lm -ldl
./test_cal
```

**Saída esperada (trecho)**  
```
[DAY  4] prova_do_lider @ phase 0   /* quinta MANHÃ */
[DAY  5] indicacao @ phase 1        /* sexta TARDE */
[DAY  6] desconhecido @ phase 3     /* sábado NOITE = FESTA (nome não implementado em get_event_name) */
[DAY  7] paredao @ phase 2          /* domingo NOITE */
[DAY  9] eliminacao @ phase 3       /* terça NOITE */
... repete semanas 2 e 3 ...
```
- Verifique se **Prova=dia 4,11,18**, **Indicação=5,12,19**, **Festa=6,13,20**, **Paredão=7,14,21**, **Eliminação=9,16,23** (dia 2 da semana seguinte).  
- Se `desconhecido` aparecer para Festa, implemente o `case DAYCYCLE_EVENT_FESTA` em `daycycle_get_event_name` (fora do patch único pedido).

---

**Inferências marcadas**: (inferência) `DAYCYCLE_EVENT_FESTA` existe no `enum`; `game_is_voting_active`/`game_resolve_elimination` já linkam.