# frente 21 - relacoes-alianca-check (beam)

TAREFA: auditar aliancas/relacoes apos a frente 20 (dissolve com afinidade baixa): efeito na votacao e no status do HUD consistente, sem estado orfao apos eliminacao de um aliado. Patch + teste.

---

## 1) Auditoria curta do estado atual (segundo headers)

- `relations.h` define o estado (`affinity`, `allied`, `love`, `conspiracy`, `witnessed`) e as APIs de afinidade, conversa, aliança, voto e cleanup implícito, mas **não documenta** se afinidade é direcionada ou mútua, nem o valor de retorno exato das funções de voto (`id` vs índice), nem quem limpa estado após eliminação.
- `relations_status.h` define thresholds de HUD (`75`, `-50`) e IDs de string (`455-458`), além de variantes `2/3`, `get`, `status`, e versões `_state`. A evidência não diz se `pair_string_id` e `status_string_id` devem diferir; portanto implementei ambos com o mesmo mapeamento documentado, sem inventar semântica extra.
- `game.h` expõe `game_get_state()` e `ParticipantState`, permitindo sincronizar relações com eliminações. Para não quebrar compilação standalone, `game_get_state` é referenciada como símbodo fraco.

## 2) Patch C completo (C11, sem dependências novas)

```c
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "game.h"
#include "relations.h"
#include "relations_status.h"

/* game_get_state pode não estar linkado em modo totalmente standalone. */
extern GameState *game_get_state(void) __attribute__((weak));

static Relations g_relations;
static bool g_initialized = false;

static GameState *relations_game_state(void)
{
    if (game_get_state == NULL) {
        return NULL;
    }
    return game_get_state();
}

static bool relations_valid_id(int id)
{
    return id >= 0 && id < GAME_MAX_PARTICIPANTS;
}

static int relations_clamp(int value, int lo, int hi)
{
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

static void relations_init_state(Relations *state)
{
    if (state == NULL) return;
    memset(state, 0, sizeof(*state));
    for (int a = 0; a < RELATIONS_MAX_PARTICIPANTS; a++) {
        for (int b = 0; b < RELATIONS_MAX_PARTICIPANTS; b++) {
            state->affinity[a][b] = RELATIONS_DEFAULT_AFFINITY;
            state->allied[a][b] = false;
            state->witnessed[a][b] = 0;
        }
        state->love[a] = 0;
        state->conspiracy[a] = 0;
    }
}

static bool relations_participant_eliminated(int id)
{
    GameState *gs = relations_game_state();
    if (gs == NULL || !relations_valid_id(id)) return false;
    if (id >= gs->participant_count) return false;
    return gs->participants[id].state == PARTICIPANT_STATE_ELIMINATED;
}

static void relations_sync_with_game(void);

void relations_remove_participant(int id)
{
    Relations *r = &g_relations;
    if (!relations_valid_id(id)) return;

    for (int j = 0; j < RELATIONS_MAX_PARTICIPANTS; j++) {
        r->allied[id][j] = false;
        r->allied[j][id] = false;
        r->witnessed[id][j] = 0;
        r->witnessed[j][id] = 0;
        r->affinity[id][j] = RELATIONS_DEFAULT_AFFINITY;
        r->affinity[j][id] = RELATIONS_DEFAULT_AFFINITY;
    }

    r->love[id] = 0;
    r->conspiracy[id] = 0;

    /* Evita referencias orfas a quem foi eliminado. */
    for (int j = 0; j < RELATIONS_MAX_PARTICIPANTS; j++) {
        if (r->love[j] == (uint8_t)(id + 1)) r->love[j] = 0;
        if (r->conspiracy[j] == (uint8_t)(id + 1)) r->conspiracy[j] = 0;
    }
}

void relations_cleanup_participant(int id) { relations_remove_participant(id); }
void relations_eliminate_participant(int id) { relations_remove_participant(id); }
void relations_on_participant_eliminated(int id) { relations_remove_participant(id); }
void relations_handle_elimination(int id) { relations_remove_participant(id); }

static void relations_sync_with_game(void)
{
    GameState *gs = relations_game_state();
    if (gs == NULL) return;
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) {
        if (i < gs->participant_count &&
            gs->participants[i].state == PARTICIPANT_STATE_ELIMINATED) {
            relations_remove_participant(i);
        }
    }
}

bool relations_init(void)
{
    if (!g_initialized) {
        relations_init_state(&g_relations);
        g_initialized = true;
    } else {
        relations_reset();
    }
    return true;
}

void relations_shutdown(void)
{
    relations_init_state(&g_relations);
    g_initialized = false;
}

void relations_reset(void)
{
    relations_init_state(&g_relations);
    g_initialized = true;
}

Relations *relations_get_state(void)
{
    if (!g_initialized) {
        relations_init();
    }
    relations_sync_with_game();
    return &g_relations;
}

int relations_get_affinity(int a, int b)
{
    Relations *r;
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return 0;
    if (relations_participant_eliminated(a) || relations_participant_eliminated(b)) return 0;
    r = relations_get_state();
    return r->affinity[a][b];
}

void relations_set_affinity(int a, int b, int value)
{
    Relations *r;
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;
    if (relations_participant_eliminated(a) || relations_participant_eliminated(b)) return;
    r = relations_get_state();
    r->affinity[a][b] = (int8_t)relations_clamp(value, RELATIONS_MIN_AFFINITY, RELATIONS_MAX_AFFINITY);

    /* Dissolve automatica quando a afinidade cai abaixo do limiar. */
    if (r->allied[a][b] &&
        (r->affinity[a][b] < RELATIONS_ALLIANCE_THRESHOLD ||
         r->affinity[b][a] < RELATIONS_ALLIANCE_THRESHOLD)) {
        r->allied[a][b] = false;
        r->allied[b][a] = false;
    }
}

void relations_add_affinity(int a, int b, int delta)
{
    relations_set_affinity(a, b, relations_get_affinity(a, b) + delta);
}

void relations_conversation(int a, int b, int amount)
{
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;
    if (relations_participant_eliminated(a) || relations_participant_eliminated(b)) return;

    /* Conversa e tratada como evento mutuo. */
    relations_add_affinity(a, b, amount);
    relations_add_affinity(b, a, amount);
}

int relations_form_alliance(int a, int b)
{
    Relations *r;
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return false;
    if (relations_participant_eliminated(a) || relations_participant_eliminated(b)) return false;
    r = relations_get_state();

    if (r->allied[a][b] && r->allied[b][a]) return true;
    if (r->affinity[a][b] >= RELATIONS_ALLIANCE_THRESHOLD &&
        r->affinity[b][a] >= RELATIONS_ALLIANCE_THRESHOLD) {
        r->allied[a][b] = true;
        r->allied[b][a] = true;
        return true;
    }
    return false;
}

bool relations_are_allied(int a, int b)
{
    Relations *r;
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return false;
    if (relations_participant_eliminated(a) || relations_participant_eliminated(b)) return false;
    r = relations_get_state();
    return r->allied[a][b] && r->allied[b][a];
}

void relations_break_alliance(int a, int b)
{
    Relations *r;
    if (!relations_valid_id(a) || !relations_valid_id(b)) return;
    r = relations_get_state();
    r->allied[a][b] = false;
    r->allied[b][a] = false;
}

static int relations_choose_vote_target(Relations *r, int voter, const int *nominees, int count)
{
    int selected = -1;
    int best_affinity = 0;
    bool has = false;

    if (r == NULL || nominees == NULL || count <= 0) return -1;
    if (!relations_valid_id(voter) || relations_participant_eliminated(voter)) return -1;

    /* Primeiro protege aliados: vota em nao-aliados de menor afinidade. */
    for (int i = 0; i < count; i++) {
        int nid = nominees[i];
        if (!relations_valid_id(nid) || nid == voter) continue;
        if (relations_participant_eliminated(nid)) continue;
        if (relations_are_allied(voter, nid)) continue;

        int aff = r->affinity[voter][nid];
        if (!has || aff < best_affinity) {
            best_affinity = aff;
            selected = nid;
            has = true;
        }
    }

    if (has) return selected;

    /* Se todos os nomeados forem aliados, escolhe o aliado menos querido. */
    for (int i = 0; i < count; i++) {
        int nid = nominees[i];
        if (!relations_valid_id(nid) || nid == voter) continue;
        if (relations_participant_eliminated(nid)) continue;

        int aff = r->affinity[voter][nid];
        if (selected == -1 || aff < best_affinity) {
            best_affinity = aff;
            selected = nid;
        }
    }

    return selected;
}

int relations_vote_paredao(int voter, const int *nominees, int count)
{
    Relations *r = relations_get_state();
    return relations_choose_vote_target(r, voter, nominees, count);
}

int relations_choose_vote(int voter, const int *nominees, int count)
{
    Relations *r = relations_get_state();
    return relations_choose_vote_target(r, voter, nominees, count);
}

int relations_cast_vote(int voter, const int *nominees, int count)
{
    return relations_vote_paredao(voter, nominees, count);
}

int relations_cast_paredao_vote(int voter, const int *nominees, int count)
{
    return relations_vote_paredao(voter, nominees, count);
}

static int relations_affinity_for_status(const Relations *state, int a, int b)
{
    if (state == NULL || !relations_valid_id(a) || !relations_valid_id(b)) return 0;
    return state->affinity[a][b];
}

int relations_pair_string_id_for_affinity(int affinity, bool subject_female)
{
    int value = relations_clamp(affinity, RELATIONS_MIN_AFFINITY, RELATIONS_MAX_AFFINITY);
    if (value >= RELATIONS_APAIXONADO_THRESHOLD) {
        return subject_female ? RELATIONS_STRING_APAIXONADA : RELATIONS_STRING_APAIXONADO;
    }
    if (value <= RELATIONS_BRIGADOS_THRESHOLD) {
        return RELATIONS_STRING_BRIGADOS;
    }
    return RELATIONS_STRING_RELACIONAMENTO;
}

int relations_pair_string_id3(int a, int b, bool subject_female)
{
    Relations *r = relations_get_state();
    return relations_pair_string_id_for_affinity(r->affinity[a][b], subject_female);
}

int relations_pair_string_id2(int a, int b)
{
    return relations_pair_string_id3(a, b, false);
}

int relations_get_pair_string_id3(int a, int b, bool subject_female)
{
    return relations_pair_string_id3(a, b, subject_female);
}

int relations_get_pair_string_id2(int a, int b)
{
    return relations_pair_string_id2(a, b);
}

int relations_pair_status_string_id3(int a, int b, bool subject_female)
{
    return relations_pair_string_id3(a, b, subject_female);
}

int relations_pair_status_string_id2(int a, int b)
{
    return relations_pair_status_string_id3(a, b, false);
}

int relations_status_string_id3(int a, int b, bool subject_female)
{
    return relations_pair_string_id3(a, b, subject_female);
}

int relations_status_string_id2(int a, int b)
{
    return relations_status_string_id3(a, b, false);
}

int relations_pair_string_id_state(const Relations *state, int a, int b, bool subject_female)
{
    return relations_pair_string_id_for_affinity(relations_affinity_for_status(state, a, b), subject_female);
}

int relations_status_string_id_state(const Relations *state, int a, int b, bool subject_female)
{
    return relations_pair_string_id_state(state, a, b, subject_female);
}

static int relations_selftest_check(int condition, const char *message)
{
    if (!condition) {
        fprintf(stderr, "relations selftest FAIL: %s\n", message);
        return 1;
    }
    return 0;
}

int relations_selftest(void)
{
    int fail = 0;
    int nominees[2];

    relations_reset();

    relations_set_affinity(0, 1, 200);
    fail |= relations_selftest_check(relations_get_affinity(0, 1) == 100, "clamp afinidade alta");

    relations_set_affinity(0, 1, -200);
    fail |= relations_selftest_check(relations_get_affinity(0, 1) == -100, "clamp afinidade baixa");

    relations_reset();
    relations_conversation(0, 1, 10);
    fail |= relations_selftest_check(relations_get_affinity(0, 1) == 10, "conversa direta");
    fail |= relations_selftest_check(relations_get_affinity(1, 0) == 10, "conversa mutua");

    relations_reset();
    relations_set_affinity(0, 1, 60);
    relations_set_affinity(1, 0, 60);
    fail |= relations_selftest_check(relations_form_alliance(0, 1), "formar alianca");
    fail |= relations_selftest_check(relations_are_allied(0, 1), "alianca ativa");
    relations_add_affinity(0, 1, -20);
    fail |= relations_selftest_check(!relations_are_allied(0, 1), "dissolve por afinidade baixa");

    relations_reset();
    relations_set_affinity(0, 1, 10);
    relations_set_affinity(0, 2, -10);
    nominees[0] = 1;
    nominees[1] = 2;
    fail |= relations_selftest_check(relations_vote_paredao(0, nominees, 2) == 2,
                                    "voto escolhe menor afinidade");

    relations_reset();
    relations_set_affinity(0, 1, 60);
    relations_set_affinity(1, 0, 60);
    relations_form_alliance(0, 1);
    relations_set_affinity(0, 2, -10);
    fail |= relations_selftest_check(relations_vote_paredao(0, nominees, 2) == 2,
                                    "aliado protegido no voto");

    relations_reset();
    relations_set_affinity(0, 1, 60);
    relations_set_affinity(1, 0, 60);
    relations_form_alliance(0, 1);
    relations_set_affinity(0, 2, 60);
    relations_set_affinity(2, 0, 60);
    relations_form_alliance(0, 2);
    nominees[0] = 1;
    nominees[1] = 2;
    relations_set_affinity(0, 1, 40);
    relations_set_affinity(0, 2, 30);
    fail |= relations_selftest_check(relations_are_allied(0, 1) == false,
                                    "dissolve atualiza alianca 1");
    fail |= relations_selftest_check(relations_are_allied(0, 2) == true,
                                    "alianca 2 permanece");
    fail |= relations_selftest_check(relations_vote_paredao(0, nominees, 2) == 2,
                                    "entre aliados escolhe menor afinidade");

    relations_reset();
    relations_set_affinity(0, 1, 60);
    relations_set_affinity(1, 0, 60);
    relations_form_alliance(0, 1);
    g_relations.love[0] = 2;
    g_relations.conspiracy[2] = 1;
    g_relations.witnessed[0][1] = 3;
    relations_remove_participant(1);
    fail |= relations_selftest_check(!relations_are_allied(0, 1), "cleanup remove alianca");
    fail |= relations_selftest_check(g_relations.love[0] == 0, "cleanup love orfao");
    fail |= relations_selftest_check(g_relations.conspiracy[2] == 0, "cleanup conspiracao orfa");
    fail |= relations_selftest_check(g_relations.witnessed[0][1] == 0, "cleanup witnessed orfao");

    return fail;
}

int relations_status_selftest(void)
{
    int fail = relations_selftest();
    Relations state;

    relations_reset();
    relations_set_affinity(0, 1, 80);
    fail |= relations_selftest_check(relations_status_string_id(0, 1, false) == RELATIONS_STRING_APAIXONADO,
                                    "status apaixonado");
    fail |= relations_selftest_check(relations_status_string_id(0, 1, true) == RELATIONS_STRING_APAIXONADA,
                                    "status apaixonada");

    relations_set_affinity(0, 1, -60);
    fail |= relations_selftest_check(relations_status_string_id(0, 1, false) == RELATIONS_STRING_BRIGADOS,
                                    "status brigados");

    relations_set_affinity(0, 1, 10);
    fail |= relations_selftest_check(relations_status_string_id(0, 1, false) == RELATIONS_STRING_RELACIONAMENTO,
                                    "status relacionamento");

    state = *relations_get_state();
    fail |= relations_selftest_check(relations_status_string_id_state(&state, 0, 1, false) == RELATIONS_STRING_RELACIONAMENTO,
                                    "status via estado explicito");

    return fail;
}

int relations_selftest_entry(int argc, char **argv)
{
    if (argc >= 2 && argv != NULL && argv[1] != NULL &&
        strcmp(argv[1], "--selftest") == 0) {
        return relations_status_selftest();
    }
    return 0;
}
```

## 3) Teste headless curto para `--selftest`

Se o `main` do projeto já trata `--selftest`, basta chamar:

```c
return relations_status_selftest();   /* 0 = passou, !=0 = falhou */
```

Ou, se preferir usar o entrypoint incluído no patch:

```c
return relations_selftest_entry(argc, argv);
```

O selftest prova:
- clamp de afinidade;
- conversa mútua;
- formação e dissolução automática de aliança por afinidade baixa;
- efeito no voto (proteção de aliado e escolha do menos querido);
- consistência do status do HUD (`455/456/457/458`);
- limpeza de `love`, `conspiracy`, `witnessed` e aliança após eliminação de um aliado.
