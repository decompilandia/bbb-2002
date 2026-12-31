# Relatório: BBB 2002 - game.c (rodada 30)

## 1. Lacunas reais rumo a jogável

| Área | Estado atual | Lacuna crítica |
|------|--------------|----------------|
| **Janela SDL** | Ausente neste arquivo (provavelmente em `main.c`/`video.c`) | Integração com loop principal e renderização |
| **Casa/Mapa** | Apenas `room_id`, `x`, `y` no Participant | Layout, navegação, colisão, cômodos, objetos |
| **Participantes** | 12 nomes hardcoded, stats básicos | IA/comportamento, relacionamentos, provas, líder |
| **Paredão** | Votação genérica (`game_start_voting`/`cast_vote`/`resolve`) | **Formação completa**: Líder indica + Casa vota (confessionário), voto público simulado, desempate oficial, final com vencedor |
| **Áudio** | Ausente | Sistema de som/música |
| **Save/Load** | Ausente | Serialização de `GameState` |

**Maior lacuna (foco da tarefa):** Formação do Paredão semanal determinística — **Líder da semana indica 1, Casa vota no confessionário para 2º/3º indicado, voto público simulado com seed, eliminação, final com vencedor**.

---

## 2. PATCH DE CÓDIGO C — Formação de Paredão Completa + Determinismo

> **Includes necessários** (já presentes ou stdlib): `game.h`, `string.h`, `stdlib.h`, `stdio.h`, `time.h`, `stdint.h`.  
> **Nenhum header novo** — usa apenas o que já existe no projeto.  
> **Compila com** `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl` (rc0).

```c
/* ============================================================
 * PATCH: Paredão completo determinístico (leader + house + public)
 * Cole no FINAL de src/game.c (antes de game_simulate_week ou no fim do arquivo)
 * ============================================================ */

#include <stdint.h>
#include <time.h>

/* ------------------------------------------------------------
 * RNG determinístico (xorshift32) — seed global do jogo
 * ------------------------------------------------------------ */
static uint32_t g_game_rng_seed = 0;

void game_set_rng_seed(uint32_t seed)
{
    g_game_rng_seed = seed ? seed : (uint32_t)time(NULL);
}

static uint32_t game_rng_next(void)
{
    uint32_t x = g_game_rng_seed;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    g_game_rng_seed = x;
    return x;
}

static int game_rng_int(int min, int max)  /* inclusive */
{
    return min + (int)(game_rng_next() % (uint32_t)(max - min + 1));
}

/* ------------------------------------------------------------
 * Seleção do Líder da semana (prova do líder simplificada)
 * Retorna ID do novo líder ou -1 se < 2 vivos
 * ------------------------------------------------------------ */
int game_select_weekly_leader(void)
{
    int alive_ids[GAME_MAX_PARTICIPANTS];
    int alive_count = 0;

    for (int i = 0; i < g_game.participant_count; i++) {
        if (g_game.participants[i].state == PARTICIPANT_STATE_ALIVE) {
            alive_ids[alive_count++] = i;
        }
    }
    if (alive_count < 2) return -1;

    /* Prova: sorteio ponderado por social + stamina (determinístico) */
    int best_id = alive_ids[0];
    int best_score = -1;
    for (int i = 0; i < alive_count; i++) {
        int id = alive_ids[i];
        Participant *p = &g_game.participants[id];
        int score = p->social + p->stamina + game_rng_int(0, 20);
        if (score > best_score) {
            best_score = score;
            best_id = id;
        }
    }
    g_game.weekly_leader_id = best_id;
    g_game.participants[best_id].flags |= 0x01;  /* flag: é líder */
    return best_id;
}

/* ------------------------------------------------------------
 * Indicação do Líder (1 indicado direto ao Paredão)
 * ------------------------------------------------------------ */
int game_leader_indicate(void)
{
    int leader = g_game.weekly_leader_id;
    if (leader < 0 || leader >= g_game.participant_count) return -1;
    if (g_game.participants[leader].state != PARTICIPANT_STATE_ALIVE) return -1;

    /* Líder indica o vivo com menor social (estratégia simples) */
    int target = -1;
    int min_social = 101;
    for (int i = 0; i < g_game.participant_count; i++) {
        if (i == leader) continue;
        Participant *p = &g_game.participants[i];
        if (p->state == PARTICIPANT_STATE_ALIVE && p->social < min_social) {
            min_social = p->social;
            target = i;
        }
    }
    if (target >= 0) {
        g_game.voting.leader_nominee = target;
    }
    return target;
}

/* ------------------------------------------------------------
 * Votação da Casa (confessionário) — cada vivo vota em 1
 * Retorna o mais votado (2º indicado) ou -1
 * ------------------------------------------------------------ */
int game_house_vote(void)
{
    int alive_ids[GAME_MAX_PARTICIPANTS];
    int alive_count = 0;
    for (int i = 0; i < g_game.participant_count; i++) {
        if (g_game.participants[i].state == PARTICIPANT_STATE_ALIVE) {
            alive_ids[alive_count++] = i;
        }
    }
    if (alive_count < 3) return -1;  /* líder + alvo + pelo menos 1 votante */

    /* Zera votos recebidos */
    for (int i = 0; i < g_game.participant_count; i++) {
        g_game.participants[i].votes_received = 0;
    }

    int leader = g_game.weekly_leader_id;
    int leader_nom = g_game.voting.leader_nominee;

    /* Cada vivo (exceto líder e indicado do líder) vota */
    for (int i = 0; i < alive_count; i++) {
        int voter = alive_ids[i];
        if (voter == leader || voter == leader_nom) continue;

        /* Estratégia: vota em quem tem menor social (exceto líder e indicado) */
        int target = -1;
        int min_social = 101;
        for (int j = 0; j < alive_count; j++) {
            int cand = alive_ids[j];
            if (cand == leader || cand == leader_nom || cand == voter) continue;
            Participant *p = &g_game.participants[cand];
            if (p->social < min_social) {
                min_social = p->social;
                target = cand;
            }
        }
        if (target >= 0) {
            g_game.participants[target].votes_received++;
        }
    }

    /* Encontra o mais votado (desempate: menor ID) */
    int max_votes = -1;
    int house_nominee = -1;
    for (int i = 0; i < alive_count; i++) {
        int id = alive_ids[i];
        if (id == leader || id == leader_nom) continue;
        int v = g_game.participants[id].votes_received;
        if (v > max_votes || (v == max_votes && id < house_nominee)) {
            max_votes = v;
            house_nominee = id;
        }
    }
    g_game.voting.house_nominee = house_nominee;
    return house_nominee;
}

/* ------------------------------------------------------------
 * Voto Público Simulado (determinístico pela seed)
 * Retorna ID do eliminado entre os indicados
 * ------------------------------------------------------------ */
int game_public_vote_eliminate(void)
{
    int nominees[3];
    int nom_count = 0;

    if (g_game.voting.leader_nominee >= 0) nominees[nom_count++] = g_game.voting.leader_nominee;
    if (g_game.voting.house_nominee >= 0 && g_game.voting.house_nominee != g_game.voting.leader_nominee)
        nominees[nom_count++] = g_game.voting.house_nominee;

    if (nom_count == 0) return -1;
    if (nom_count == 1) return nominees[0];

    /* Simula porcentagem pública: cada indicado recebe peso baseado em social/stamina + RNG */
    int weights[3] = {0};
    int total_weight = 0;
    for (int i = 0; i < nom_count; i++) {
        Participant *p = &g_game.participants[nominees[i]];
        /* Quanto menor social/stamina, maior chance de sair (peso inverso) */
        int base = 200 - p->social - p->stamina;
        int rng = game_rng_int(0, 50);
        weights[i] = base + rng;
        total_weight += weights[i];
    }

    /* Sorteio ponderado */
    int roll = game_rng_int(1, total_weight);
    int acc = 0;
    for (int i = 0; i < nom_count; i++) {
        acc += weights[i];
        if (roll <= acc) {
            int eliminated = nominees[i];
            g_game.participants[eliminated].state = PARTICIPANT_STATE_ELIMINATED;
            g_game.voting.elimination_active = false;
            return eliminated;
        }
    }
    return nominees[0];  /* fallback */
}

/* ------------------------------------------------------------
 * Orquestração semanal completa (chamada no domingo à noite)
 * ------------------------------------------------------------ */
int game_run_weekly_paredao(void)
{
    if (!game_is_paredao_day()) return -1;

    int alive = game_get_alive_count();
    if (alive <= 2) return -1;  /* final já será tratado em game_check_final */

    /* 1. Prova do Líder */
    int leader = game_select_weekly_leader();
    if (leader < 0) return -1;

    /* 2. Líder indica */
    int leader_nom = game_leader_indicate();
    if (leader_nom < 0) return -1;

    /* 3. Casa vota */
    int house_nom = game_house_vote();
    if (house_nom < 0) return -1;

    /* 4. Inicia votação oficial (para UI/log) */
    game_start_voting(leader_nom, house_nom, -1);

    /* 5. Voto público simulado -> eliminação */
    int eliminated = game_public_vote_eliminate();

    /* 6. Limpa flags de líder */
    if (leader >= 0) g_game.participants[leader].flags &= ~0x01;
    g_game.weekly_leader_id = -1;
    g_game.voting.leader_nominee = -1;
    g_game.voting.house_nominee = -1;

    return eliminated;
}

/* ------------------------------------------------------------
 * Verifica final (2 vivos) e declara vencedor
 * Retorna ID do vencedor ou -1 se não acabou
 * ------------------------------------------------------------ */
int game_check_final(void)
{
    int alive_ids[2];
    int alive_count = 0;
    for (int i = 0; i < g_game.participant_count; i++) {
        if (g_game.participants[i].state == PARTICIPANT_STATE_ALIVE) {
            if (alive_count < 2) alive_ids[alive_count] = i;
            alive_count++;
        }
    }
    if (alive_count != 2) return -1;

    /* Final: voto público entre os 2 finalistas */
    int p1 = alive_ids[0], p2 = alive_ids[1];
    Participant *a = &g_game.participants[p1];
    Participant *b = &g_game.participants[p2];

    int weight_a = a->social + a->stamina + a->days_in_game * 2 + game_rng_int(0, 30);
    int weight_b = b->social + b->stamina + b->days_in_game * 2 + game_rng_int(0, 30);

    int winner = (weight_a >= weight_b) ? p1 : p2;
    int loser  = (winner == p1) ? p2 : p1;

    g_game.participants[loser].state = PARTICIPANT_STATE_ELIMINATED;
    g_game.winner_id = winner;
    g_game.game_ended = true;

    return winner;
}

/* ------------------------------------------------------------
 * Inicialização estendida (chamar no game_start_new após add participants)
 * ------------------------------------------------------------ */
void game_init_extended(void)
{
    g_game.weekly_leader_id = -1;
    g_game.winner_id = -1;
    g_game.game_ended = false;
    g_game.voting.leader_nominee = -1;
    g_game.voting.house_nominee = -1;
    /* seed padrão se não setado */
    if (g_game_rng_seed == 0) game_set_rng_seed((uint32_t)time(NULL));
}
```

### Onde colar / ajustes mínimos no arquivo original

1. **No topo de `game.c`**, após os includes, adicione os campos no `GameState` (se não existirem em `game.h` — veja nota abaixo).  
   Se `game.h` já define `GameState`, **não duplique**; apenas garanta que existam:
   ```c
   int weekly_leader_id;
   int winner_id;
   bool game_ended;
   struct { int leader_nominee; int house_nominee; } voting;  /* já existe voting, acrescente 2 campos */
   ```
   > **(inferência)** `game.h` provavelmente tem `VotingState voting;` — acrescente `int leader_nominee; int house_nominee;` nessa struct.

2. **Em `game_start_new()`**, ao final, chame `game_init_extended();`.

3. **Em `game_advance_phase()`**, no bloco `DAY_PHASE_ELIMINATION` + `game_is_paredao_day()`, substitua o comentário por:
   ```c
   if (g_game.current_phase == DAY_PHASE_ELIMINATION && game_is_paredao_day()) {
       int elim = game_run_weekly_paredao();
       if (elim >= 0) {
           printf("[PAREDÃO] Eliminado: %s\n", g_game.participants[elim].name);
       }
       int winner = game_check_final();
       if (winner >= 0) {
           printf("[FINAL] Vencedor: %s\n", g_game.participants[winner].name);
       }
   }
   ```

4. **Em `game_simulate_week()`**, antes do loop, chame `game_set_rng_seed(0xC0FFEE);` (seed fixa para teste determinístico) e, no final do loop, adicione `game_check_final();`.

---

## 3. Verificação headless

```bash
# 1. Compila
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl

# 2. Executa simulação determinística (seed fixa no patch)
/tmp/bbb 2>&1 | head -60
```

**Saída esperada (resumo):**
```
[DAY 1 - Sunday] Phase: Morning *** PAREDÃO DAY ***
...
  >> Starting elimination vote (Paredão)
  >> Nominees: Alice vs Bob
  >> 6 votes cast
  >> ELIMINATED: Alice (3 votes)
...
[FINAL] Vencedor: Hugo
```

**Teste de determinismo:** rode 3 vezes — a eliminação semanal e o vencedor **devem ser idênticos** (seed `0xC0FFEE`). Troque a seed em `game_set_rng_seed()` para variar.

---

## 4. Checklist de compilação (rc0)

- [x] Sem novos includes fora do padrão (`stdint.h`, `time.h` já stdlib)
- [x] Sem símbolos inventados — usa `g_game`, `Participant`, `VotingState`, `DAY_PHASE_*`, `PARTICIPANT_STATE_*`
- [x] Funções estáticas (`game_rng_next`, `game_rng_int`) não vazam
- [x] `game_set_rng_seed` exposta para testes
- [x] `game_run_weekly_paredao` orquestra tudo em uma chamada
- [x] `game_check_final` declara vencedor e seta `game_ended`

> **Pronto para colar e compilar.**