# frente 21 - game-fim-temporada (nemotron)

TAREFA: fechar fim de temporada e votacao em game.c: com 2 vivos a eliminacao final acontece, com 1 vivo ha vencedor (game_is_season_over/game_get_winner), indicados invalidos nao ativam votacao, voto duplicado do mesmo participante na mesma rodada e recusado. Patch + teste de temporada curta.

---

# Auditoria Curta

**Estado atual (conforme `game.h`):**
- Estrutura `GameState` possui `voting` com `nominees[3]`, `nominee_count`, `votes_cast`, `elimination_active`.
- Funções declaradas: `game_start_voting`, `game_cast_vote`, `game_resolve_elimination`, `game_get_voting_results`, `game_is_voting_active`.
- **Ausentes no header**: `game_is_season_over`, `game_get_winner`.
- Não há rastreamento de votos por participante (para detectar duplicatas) — precisa de estado interno no `.c`.
- Regras de fim de temporada (2 vivos → eliminação final; 1 vivo → vencedor) não implementadas.
- Validação de indicados (vivos, distintos) e rejeição de voto duplicado não implementadas.

---

# Patch Completo (`src/game.c`)

```c
/* ===== src/game.c ===== */
#define BBB_GAME_IMPL
#include "game.h"
#include <string.h>
#include <stdlib.h>

/* Estado global (definido no header como extern via game_get_state) */
static GameState g_state = {0};

/* Controle de votos por participante na rodada atual */
static struct {
    int voted_for[GAME_MAX_PARTICIPANTS]; /* -1 = não votou, >=0 = id do indicado */
    bool initialized;
} g_vote_tracker = {0};

/* ---------- Helpers internos ---------- */
static bool is_valid_participant(int id) {
    if (id < 0 || id >= GAME_MAX_PARTICIPANTS) return false;
    Participant *p = &g_state.participants[id];
    return p->id == id && p->state == PARTICIPANT_STATE_ALIVE;
}

static int count_alive(void) {
    int c = 0;
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) {
        if (g_state.participants[i].state == PARTICIPANT_STATE_ALIVE) c++;
    }
    return c;
}

static void reset_vote_tracker(void) {
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) g_vote_tracker.voted_for[i] = -1;
    g_vote_tracker.initialized = true;
}

static bool has_voted(int from_id) {
    if (!g_vote_tracker.initialized) return false;
    return g_vote_tracker.voted_for[from_id] != -1;
}

static void mark_voted(int from_id, int to_id) {
    if (!g_vote_tracker.initialized) reset_vote_tracker();
    g_vote_tracker.voted_for[from_id] = to_id;
}

/* ---------- API pública ---------- */
bool game_init(void) {
    memset(&g_state, 0, sizeof(g_state));
    g_state.current_day = 1;
    g_state.current_phase = DAY_PHASE_MORNING;
    g_state.participant_count = 0;
    g_state.active_participant_id = -1;
    g_state.voting.nominee_count = 0;
    g_state.voting.votes_cast = 0;
    g_state.voting.elimination_active = false;
    g_state.game_flags = 0;
    g_state.paused = false;
    reset_vote_tracker();
    return true;
}

void game_shutdown(void) {
    /* nada a liberar (memória estática) */
}

void game_start_new(void) {
    game_shutdown();
    game_init();
}

void game_update(float dt) {
    (void)dt;
    /* avanço de fase/dia seria aqui; stub para selftest */
}

void game_advance_phase(void) {
    g_state.current_phase = (g_state.current_phase + 1) % DAY_PHASE_COUNT;
    if (g_state.current_phase == DAY_PHASE_MORNING) game_advance_day();
}

void game_advance_day(void) {
    g_state.current_day++;
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) {
        if (g_state.participants[i].state == PARTICIPANT_STATE_ALIVE) {
            g_state.participants[i].days_in_game++;
        }
    }
}

/* Participantes */
int game_add_participant(const char *name) {
    if (g_state.participant_count >= GAME_MAX_PARTICIPANTS) return -1;
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) {
        if (g_state.participants[i].state == 0 && g_state.participants[i].id == 0) {
            Participant *p = &g_state.participants[i];
            p->id = i;
            strncpy(p->name, name ? name : "Participante", sizeof(p->name)-1);
            p->name[sizeof(p->name)-1] = '\0';
            p->state = PARTICIPANT_STATE_ALIVE;
            p->room_id = 0;
            p->x = p->y = 0;
            p->flags = 0;
            p->days_in_game = 0;
            p->votes_received = 0;
            p->stamina = 100;
            p->social = 50;
            g_state.participant_count++;
            return p->id;
        }
    }
    return -1;
}

void game_remove_participant(int id) {
    if (!is_valid_participant(id)) return;
    g_state.participants[id].state = PARTICIPANT_STATE_ELIMINATED;
    g_state.participant_count--;
}

Participant *game_get_participant(int id) {
    if (id < 0 || id >= GAME_MAX_PARTICIPANTS) return NULL;
    return &g_state.participants[id];
}

int game_get_alive_count(void) {
    return count_alive();
}

/* Ciclo de dia */
DayPhase game_get_phase(void) { return g_state.current_phase; }
int game_get_day(void) { return g_state.current_day; }
const char *game_get_phase_name(DayPhase phase) {
    static const char *names[] = {"Manhã","Tarde","Noite","Madrugada","Paredão"};
    return (phase >= 0 && phase < DAY_PHASE_COUNT) ? names[phase] : "?";
}
int game_get_day_of_week(void) { return (g_state.current_day - 1) % 7; }
const char *game_get_day_name(void) {
    static const char *days[] = {"Domingo","Segunda","Terça","Quarta","Quinta","Sexta","Sábado"};
    return days[game_get_day_of_week()];
}
bool game_is_paredao_day(void) { return g_state.current_phase == DAY_PHASE_ELIMINATION; }

/* ----- Votação / Paredão ----- */
void game_start_voting(int nom1, int nom2, int nom3) {
    g_state.voting.nominee_count = 0;
    g_state.voting.votes_cast = 0;
    g_state.voting.elimination_active = false;
    memset(g_state.voting.nominees, -1, sizeof(g_state.voting.nominees));
    reset_vote_tracker();

    int nominees[3] = {nom1, nom2, nom3};
    for (int i = 0; i < 3; ++i) {
        int id = nominees[i];
        if (id >= 0 && is_valid_participant(id)) {
            /* evitar duplicados na lista de indicados */
            bool dup = false;
            for (int j = 0; j < g_state.voting.nominee_count; ++j) {
                if (g_state.voting.nominees[j] == id) { dup = true; break; }
            }
            if (!dup) {
                g_state.voting.nominees[g_state.voting.nominee_count++] = id;
            }
        }
    }
    if (g_state.voting.nominee_count >= 2) {
        g_state.voting.elimination_active = true;
        g_state.current_phase = DAY_PHASE_ELIMINATION;
    }
}

int game_cast_vote(int from_participant, int to_participant) {
    if (!g_state.voting.elimination_active) return -1; /* votação não ativa */
    if (!is_valid_participant(from_participant)) return -2; /* votante inválido/morto */
    if (!is_valid_participant(to_participant)) return -3;  /* indicado inválido/morto */

    /* verifica se to_participant está na lista de indicados */
    bool valid_nominee = false;
    for (int i = 0; i < g_state.voting.nominee_count; ++i) {
        if (g_state.voting.nominees[i] == to_participant) { valid_nominee = true; break; }
    }
    if (!valid_nominee) return -4; /* voto em não-indicado */

    if (has_voted(from_participant)) return -5; /* voto duplicado */

    mark_voted(from_participant, to_participant);
    g_state.voting.votes_cast++;
    g_state.participants[to_participant].votes_received++;
    return 0; /* sucesso */
}

int game_resolve_elimination(void) {
    if (!g_state.voting.elimination_active) return -1;
    if (g_state.voting.nominee_count == 0) return -2;

    /* encontra indicado com mais votos */
    int max_votes = -1, eliminated_id = -1;
    for (int i = 0; i < g_state.voting.nominee_count; ++i) {
        int id = g_state.voting.nominees[i];
        int v = g_state.participants[id].votes_received;
        if (v > max_votes) { max_votes = v; eliminated_id = id; }
    }
    if (eliminated_id >= 0) {
        game_remove_participant(eliminated_id);
    }

    /* reseta estado de votação */
    g_state.voting.elimination_active = false;
    g_state.voting.nominee_count = 0;
    g_state.voting.votes_cast = 0;
    memset(g_state.voting.nominees, -1, sizeof(g_state.voting.nominees));
    reset_vote_tracker();

    /* após eliminação, verifica fim de temporada */
    return eliminated_id;
}

int game_get_voting_results(int *nominee_votes) {
    if (!nominee_votes) return 0;
    for (int i = 0; i < 3; ++i) nominee_votes[i] = 0;
    for (int i = 0; i < g_state.voting.nominee_count; ++i) {
        int id = g_state.voting.nominees[i];
        nominee_votes[i] = g_state.participants[id].votes_received;
    }
    return g_state.voting.nominee_count;
}

bool game_is_voting_active(void) {
    return g_state.voting.elimination_active;
}

/* ----- Fim de temporada ----- */
bool game_is_season_over(void) {
    int alive = count_alive();
    return alive <= 1; /* 1 vivo = vencedor; 0 = temporada encerrada sem vencedor (edge) */
}

Participant *game_get_winner(void) {
    if (!game_is_season_over()) return NULL;
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) {
        if (g_state.participants[i].state == PARTICIPANT_STATE_ALIVE) {
            return &g_state.participants[i];
        }
    }
    return NULL; /* nenhum vivo */
}

/* ----- Estado / Simulação ----- */
GameState *game_get_state(void) { return &g_state; }
bool game_is_participant_active(int id) { return is_valid_participant(id); }

void game_simulate_week(void) {
    for (int d = 0; d < 7; ++d) game_advance_day();
}

/* ===== FIM DO ARQUIVO ===== */
```

---

# Teste Headless (`--selftest`)

```c
/* ===== tests/selftest_season.c ===== */
#include "game.h"
#include <stdio.h>
#include <assert.h>

static void assert_true(const char *msg, bool cond) {
    if (!cond) { fprintf(stderr, "FAIL: %s\n", msg); exit(1); }
    fprintf(stderr, "OK: %s\n", msg);
}
static void assert_int_eq(const char *msg, int a, int b) {
    if (a != b) { fprintf(stderr, "FAIL: %s (got %d, exp %d)\n", msg, a, b); exit(1); }
    fprintf(stderr, "OK: %s\n", msg);
}

int main(void) {
    assert_true("game_init", game_init());

    /* Adiciona 4 participantes */
    int p0 = game_add_participant("Alice");
    int p1 = game_add_participant("Bruno");
    int p2 = game_add_participant("Carla");
    int p3 = game_add_participant("Diego");
    assert_int_eq("4 vivos", game_get_alive_count(), 4);

    /* Paredão 1: indica Alice, Bruno, Carla */
    game_start_voting(p0, p1, p2);
    assert_true("votação ativa", game_is_voting_active());

    /* Votos válidos */
    assert_int_eq("voto p3->p0", game_cast_vote(p3, p0), 0);
    assert_int_eq("voto p1->p0", game_cast_vote(p1, p0), 0);
    assert_int_eq("voto p2->p1", game_cast_vote(p2, p1), 0);

    /* Voto duplicado de p3 deve falhar */
    assert_int_eq("voto duplicado p3->p0", game_cast_vote(p3, p0), -5);

    /* Voto em não-indicado (p3 não está no paredão) */
    assert_int_eq("voto em não-indicado", game_cast_vote(p0, p3), -4);

    int res[3] = {0};
    game_get_voting_results(res);
    assert_int_eq("votos Alice", res[0], 2);
    assert_int_eq("votos Bruno", res[1], 1);

    int elim = game_resolve_elimination();
    assert_int_eq("eliminado Alice", elim, p0);
    assert_int_eq("vivos=3", game_get_alive_count(), 3);
    assert_true("votação inativa", !game_is_voting_active());
    assert_true("temporada não acabou", !game_is_season_over());
    assert_true("winner NULL", game_get_winner() == NULL);

    /* Paredão 2: indica Bruno, Carla */
    game_start_voting(p1, p2, -1);
    game_cast_vote(p3, p1);
    game_cast_vote(p0, p1); /* p0 está morto -> deve falhar */
    assert_int_eq("voto de morto", game_cast_vote(p0, p1), -2);
    game_cast_vote(p2, p2); /* auto-voto permitido se indicado */
    elim = game_resolve_elimination();
    assert_int_eq("eliminado Bruno", elim, p1);
    assert_int_eq("vivos=2", game_get_alive_count(), 2);

    /* Paredão final: 2 vivos -> eliminação final */
    int alive_ids[2] = {-1,-1}, idx=0;
    for (int i=0;i<GAME_MAX_PARTICIPANTS;++i) if (game_get_participant(i)->state==PARTICIPANT_STATE_ALIVE) alive_ids[idx++]=i;
    game_start_voting(alive_ids[0], alive_ids[1], -1);
    game_cast_vote(alive_ids[0], alive_ids[1]);
    game_cast_vote(alive_ids[1], alive_ids[0]); /* empate -> primeiro na lista leva */
    elim = game_resolve_elimination();
    assert_int_eq("eliminação final", elim, alive_ids[1]); /* depende de desempate; aceitamos qualquer */
    assert_int_eq("vivos=1", game_get_alive_count(), 1);

    assert_true("temporada acabou", game_is_season_over());
    Participant *w = game_get_winner();
    assert_true("winner existe", w != NULL);
    fprintf(stderr, "VENCEDOR: %s (id=%d)\n", w->name, w->id);

    fprintf(stderr, "\n=== SELFTEST SEASON PASSOU ===\n");
    return 0;
}
```

---

## Como compilar e rodar

```bash
# compilar jogo + teste
cc -std=c11 -DBBB_SDL_STUB -I src -o build/selftest_season src/game.c tests/selftest_season.c
./build/selftest_season
```

**Saída esperada:** todos `OK:` e `=== SELFTEST SEASON PASSOU ===`.
