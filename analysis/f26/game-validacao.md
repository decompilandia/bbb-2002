# Auditoria de Validação — `src/game.c` (BBB 2002)

> **Escopo**: Apenas o código apresentado. Nenhuma função, offset ou estrutura externa foi inventada.  
> **Convenção**: Itens marcados com **(inferência)** decorrem de leitura do código fornecido; não há headers `game.h`/`roster.h` anexos.

---

## 1. Entradas aceitas sem validação

| Função / Ponto de Entrada | Entrada Não Validada | Consequência |
|---------------------------|----------------------|--------------|
| `game_add_participant(const char *name)` | `name == NULL` | `strncpy` dereferencia ponteiro nulo → **UB/segfault** |
| `game_update(float dt)` | `dt` é `NaN`, `+inf`, `-inf`, negativo ou enorme | Acumulação em `day_tick` (int) ignora `dt`; simulação **frame-rate dependent** e instável com valores patológicos |
| `game_start_new()` → `roster_get(i)` | `roster_get(i)` retorna `NULL` (i ≥ tamanho do roster) | `roster_get(i)->name` dereferencia `NULL` → **segfault** |
| `game_simulate_week()` → `roster_get(i)` | Idem acima | Idem |
| `game_cast_vote(int from, int to)` | `from == to` (auto-voto) | Permite que indicado vote em si mesmo — **regra de negócio violada** |
| `game_cast_vote(-1, to)` (voto público) | Múltiplas chamadas com `from = -1` | `s_voted_mask` **não rastreia voto público** → *ballot stuffing* ilimitado |
| `game_start_voting(nom1, nom2, nom3)` | Chamada repetida sem `game_resolve_elimination()` | Estado anterior **silenciosamente sobrescrito** (votos, indicados, máscara) |
| `game_resolve_elimination()` | Votos zerados para todos indicados | Elimina o **primeiro indicado** por *tie-break* implícito — **comportamento não documentado** |
| `game_get_day_of_week()` | — | Fórmula `((day+1)%7)` faz **dia 1 = Terça**, dia 7 = Segunda → **Paredão (domingo) nunca cai no dia 7, 14, 21…** |
| `game_advance_phase()` | — | Transição `ELIMINATION → MORNING` avança dia; **fase `ELIMINATION` dura 1 tick** — intencional? (inferência) |
| `s_voted_mask` (static) | Não zerado em `game_init()`/`game_shutdown()` | Persiste entre partidas se `game_start_voting` não for chamado antes do primeiro voto — **baixo risco** |
| `game_get_voting_results(int *out)` | `out` válido mas `nominee_count` corrompido (inferência: só escrito em `start_voting`) | Leitura fora de `nominees[3]` — **não observado no código atual** |

> **Não há** validação de tamanhos negativos, overflow de `int` (dias, votos, ticks) nem de índices de fase/dia — estes são controlados internamente por módulo 5/7.

---

## 2. Bugs Concretos — Cenário Gatilho + Correção Mínima

### BUG-01: `game_add_participant` aceita `name == NULL`
**Cenário**: `game_add_participant(NULL)`  
**Falha**: `strncpy(p->name, NULL, ...)` → UB/segfault.  
**Correção**:
```c
int game_add_participant(const char *name)
{
    if (!name) return -1;                     /* NOVO */
    if (g_game.participant_count >= GAME_MAX_PARTICIPANTS) return -1;
    /* ... resto inalterado ... */
}
```

---

### BUG-02: `game_update` ignora `dt` e não valida `NaN/inf`
**Cenário**: Motor chama `game_update(NAN)` ou `game_update(-1e9f)`  
**Falha**: `day_tick++` por frame → velocidade ligada a FPS; valores patológicos não detectados.  
**Correção** (acumulador simples, mantém assinatura):
```c
void game_update(float dt)
{
    if (g_game.paused) return;
    if (!(dt > 0.0f && dt < 1.0f)) dt = 1.0f / 60.0f;  /* NOVO: sanitiza dt */
    static float acc = 0.0f;                           /* NOVO: acumulador */
    acc += dt;
    const float phase_sec = 1.0f;                      /* 1s por fase (exemplo) */
    while (acc >= phase_sec) {
        game_advance_phase();
        acc -= phase_sec;
    }
}
```
> **Nota**: `TICKS_PER_PHASE` deixa de ser usado; ajuste `phase_sec` conforme design original.

---

### BUG-03: `game_start_new` / `game_simulate_week` dereferenciam `roster_get(i)` sem checar `NULL`
**Cenário**: Roster tem < 12 (ou < 8) entradas.  
**Falha**: `roster_get(i)->name` → segfault.  
**Correção** (em ambos os loops):
```c
for (int i = 0; i < 12; i++) {           /* ou name_count em simulate_week */
    const RosterEntry *e = roster_get(i); /* NOVO */
    if (!e) break;                        /* NOVO */
    int id = game_add_participant(e->name);
    /* ... */
}
```

---

### BUG-04: `game_start_voting` permite reentrada silenciosa
**Cenário**: `game_start_voting(a,b,-1)` → votos → `game_start_voting(c,d,-1)` sem `resolve`.  
**Falha**: Votos, indicados e `s_voted_mask` perdidos; estado inconsistente.  
**Correção**:
```c
void game_start_voting(int nom1, int nom2, int nom3)
{
    if (g_game.voting.elimination_active) return;  /* NOVO: bloqueia reentrada */
    /* ... resto inalterado ... */
}
```

---

### BUG-05: `game_cast_vote` permite auto-voto e *ballot stuffing* público
**Cenário A**: Indicado vota em si mesmo (`from == to`).  
**Cenário B**: Loop `game_cast_vote(-1, nominee)` N vezes.  
**Falha**: Regras de votação violadas.  
**Correção**:
```c
int game_cast_vote(int from_participant, int to_participant)
{
    if (!g_game.voting.elimination_active) return -1;
    if (from_participant >= 0) {
        if (from_participant >= g_game.participant_count) return -2;
        if (g_game.participants[from_participant].state == PARTICIPANT_STATE_ELIMINATED) return -3;
        if (from_participant == to_participant) return -7;          /* NOVO: auto-voto */
        if (s_voted_mask & (1u << from_participant)) return -6;
    } else {
        static bool public_voted = false;                           /* NOVO: 1 voto público */
        if (public_voted) return -8;
        public_voted = true;
    }
    /* validação de nominee inalterada ... */
    if (from_participant >= 0) s_voted_mask |= (1u << from_participant);
    return 0;
}
```
> `public_voted` zera em `game_start_voting` (adicionar `public_voted = false;` lá).

---

### BUG-06: `game_resolve_elimination` não limpa struct `voting`
**Cenário**: Após eliminação, `game_get_voting_results(buf)` ainda retorna indicados/votos antigos.  
**Falha**: Estado residual exposto.  
**Correção**:
```c
int game_resolve_elimination(void)
{
    if (!g_game.voting.elimination_active) return -1;
    /* ... lógica de contagem inalterada ... */
    if (eliminated_id >= 0) {
        g_game.participants[eliminated_id].state = PARTICIPANT_STATE_ELIMINATED;
    }
    g_game.voting.elimination_active = false;
    g_game.voting.nominee_count = 0;          /* NOVO */
    g_game.voting.votes_cast = 0;             /* NOVO */
    g_game.voting.nominees[0] = g_game.voting.nominees[1] = g_game.voting.nominees[2] = -1; /* NOVO */
    return eliminated_id;
}
```

---

### BUG-07: `game_get_day_of_week` — fórmula errada para domingo
**Cenário**: Dia 7, 14, 21… deveriam ser domingo (Paredão).  
**Falha**: `(day+1)%7` → dia 1=Terça, dia 7=Segunda. `game_is_paredao_day()` (`dow==0`) dispara nos dias 6, 13, 20…  
**Correção** (dia 1 = domingo → índice 0):
```c
int game_get_day_of_week(void)
{
    return (g_game.current_day - 1) % 7;      /* ERA: (current_day + 1) % 7 */
}
```

---

### BUG-08: `game_simulate_week` usa array `names[]` errado na impressão
**Cenário**: Simulação imprime `names[i]` mas cadastra `roster_get(i)->name`.  
**Falha**: Nomes exibidos ≠ nomes cadastrados (se roster ≠ array local).  
**Correção**:
```c
printf("  - %s (ID=%d)\n", roster_get(i)->name, id);  /* ERA: names[i] */
```

---

### BUG-09: `s_voted_mask` não resetado em `game_init`/`game_shutdown`
**Cenário**: `game_shutdown()` → `game_init()` → `game_cast_vote` (sem `start_voting` prévio).  
**Falha**: Máscara suja pode bloquear primeiro voto legítimo.  
**Correção**:
```c
bool game_init(void)
{
    memset(&g_game, 0, sizeof(GameState));
    s_voted_mask = 0;                          /* NOVO */
    /* ... */
}
void game_shutdown(void)
{
    memset(&g_game, 0, sizeof(GameState));
    s_voted_mask = 0;                          /* NOVO */
}
```

---

## 3. Teste Headless `--selftest`

Adicione ao final de `game.c` (compilação condicional) e chame via `main()` quando `argv[1] == "--selftest"`.

```c
#ifdef SELFTEST
#include <assert.h>
#include <math.h>
#include <stdio.h>

static void test_add_null_name(void)
{
    game_init();
    assert(game_add_participant(NULL) == -1);
    game_shutdown();
    puts("OK: test_add_null_name");
}

static void test_update_nan_dt(void)
{
    game_init();
    game_update(NAN);          /* não deve travar */
    game_update(INFINITY);
    game_update(-1e9f);
    game_shutdown();
    puts("OK: test_update_nan_dt");
}

static void test_roster_null_safety(void)
{
    /* Simula roster curto: não temos roster.h, então só verificamos que não crasha
     * chamando game_start_new com GAME_MAX_PARTICIPANTS=12.
     * Se roster_get retornar NULL, o loop deve quebrar sem segfault. */
    game_init();
    game_start_new();          /* depende de roster_get; em build de teste, mock roster_get */
    game_shutdown();
    puts("OK: test_roster_null_safety (build requer mock de roster_get)");
}

static void test_voting_reentry_blocked(void)
{
    game_init();
    game_add_participant("A"); game_add_participant("B"); game_add_participant("C");
    game_start_voting(0, 1, -1);
    int first_nom0 = g_game.voting.nominees[0];
    game_start_voting(1, 2, -1);           /* tentativa de reentrada */
    assert(g_game.voting.nominees[0] == first_nom0);  /* estado inalterado */
    game_shutdown();
    puts("OK: test_voting_reentry_blocked");
}

static void test_self_vote_rejected(void)
{
    game_init();
    game_add_participant("A"); game_add_participant("B");
    game_start_voting(0, 1, -1);
    assert(game_cast_vote(0, 0) == -7);    /* auto-voto bloqueado */
    game_shutdown();
    puts("OK: test_self_vote_rejected");
}

static void test_public_vote_once(void)
{
    game_init();
    game_add_participant("A"); game_add_participant("B");
    game_start_voting(0, 1, -1);
    assert(game_cast_vote(-1, 0) == 0);
    assert(game_cast_vote(-1, 0) == -8);   /* segundo voto público bloqueado */
    game_shutdown();
    puts("OK: test_public_vote_once");
}

static void test_resolve_clears_voting(void)
{
    game_init();
    game_add_participant("A"); game_add_participant("B");
    game_start_voting(0, 1, -1);
    game_cast_vote(0, 1);
    game_resolve_elimination();
    assert(g_game.voting.elimination_active == false);
    assert(g_game.voting.nominee_count == 0);
    assert(g_game.voting.votes_cast == 0);
    game_shutdown();
    puts("OK: test_resolve_clears_voting");
}

static void test_day_of_week_sunday(void)
{
    game_init();
    g_game.current_day = 1;  assert(game_get_day_of_week() == 0);  /* domingo */
    g_game.current_day = 7;  assert(game_get_day_of_week() == 0);  /* domingo */
    g_game.current_day = 8;  assert(game_get_day_of_week() == 1);  /* segunda */
    game_shutdown();
    puts("OK: test_day_of_week_sunday");
}

static void test_voted_mask_reset(void)
{
    game_init();
    game_add_participant("A"); game_add_participant("B");
    game_start_voting(0, 1, -1);
    game_cast_vote(0, 1);
    game_shutdown();                 /* zera máscara */
    game_init();
    game_add_participant("A"); game_add_participant("B");
    game_start_voting(0, 1, -1);
    assert(game_cast_vote(0, 1) == 0);  /* não bloqueado por máscara velha */
    game_shutdown();
    puts("OK: test_voted_mask_reset");
}

void game_selftest(void)
{
    test_add_null_name();
    test_update_nan_dt();
    test_roster_null_safety();
    test_voting_reentry_blocked();
    test_self_vote_rejected();
    test_public_vote_once();
    test_resolve_clears_voting();
    test_day_of_week_sunday();
    test_voted_mask_reset();
    puts("\n=== TODOS OS TESTES PASSARAM ===");
}
#endif /* SELFTEST */
```

### Integração no `main` (fora do módulo, ex.: `main.c`)
```c
int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
        game_selftest();
        return 0;
    }
    /* ... jogo normal ... */
}
```

### Compilação
```bash
cc -DSELFTEST -o bbb_test src/game.c src/roster.c ... && ./bbb_test --selftest
```

---

## Resumo de Ações

| ID | Arquivo | Função | Ação |
|----|---------|--------|------|
| 01 | game.c | `game_add_participant` | `if (!name) return -1;` |
| 02 | game.c | `game_update` | Sanitiza `dt` + acumulador de tempo real |
| 03 | game.c | `game_start_new`, `game_simulate_week` | Checar `roster_get(i)` antes de dereferenciar |
| 04 | game.c | `game_start_voting` | `if (voting.elimination_active) return;` |
| 05 | game.c | `game_cast_vote` | Bloquear `from==to` (-7) e voto público duplicado (-8) |
| 06 | game.c | `game_resolve_elimination` | Zerar `nominee_count`, `votes_cast`, `nominees[]` |
| 07 | game.c | `game_get_day_of_week` | `(current_day - 1) % 7` |
| 08 | game.c | `game_simulate_week` | Imprimir `roster_get(i)->name` |
| 09 | game.c | `game_init`, `game_shutdown` | `s_voted_mask = 0;` |
| 10 | game.c | (novo) | Bloco `#ifdef SELFTEST` + `game_selftest()` |

> **Nenhuma alteração de assinatura, layout de struct ou variável global além do exposto.**  
> **Todos os patches são *drop-in* no código fornecido.**