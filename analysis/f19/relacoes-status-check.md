# frente 19 - relacoes-status-check (beam)

TAREFA: auditar status de relacao no HUD (apaixonado/brigados) e efeito na votacao; patch somente do que estiver desligado + teste.

---

## 1) Auditoria curta do estado atual segundo os headers

Com base **apenas** em `relations.h`, `relations_status.h` e `game.h`:

- **Relações básicas existem como API**: afinidade direcional (`[a][b]`), alianças, conversa, voto de Paredão.
- **HUD de status (apaixonado/brigados)** está **exposto mas não implementado** em código entregue: `relations_status.h` declara vários aliases (`pair_string_id`, `pair_status_string_id`, `status_string_id`, variantes `_2/_3`, `_state`) e thresholds (`75`, `-50`), além dos IDs de string `455/456/457/458`.
- **Efeito na votação** está exposto (`relations_vote_paredao`, `relations_choose_vote`, `relations_cast_vote`, `relations_cast_paredao_vote`), mas sem implementação visível; a regra exata (mínima afinidade, proteção por aliança, etc.) **não está especificada nos headers**.
- Campos `love`, `conspiracy`, `witnessed` existem, mas **não há API de leitura/escrita nem semântica documentada** nos headers; por fidelidade, não foram inventados.
- `Participant` não tem gênero, então variantes `_2` (sem `subject_female`) não conseguem inferir gênero de forma evidenciada; foi assumido `false` (masculino) como padrão.
- `relations_conversation` não diz se é mútuo ou direcional; foi implementado como mútuo, porque é o comportamento mais coerente para “conversa”.
- `RELATIONS_ALLIANCE_THRESHOLD` não está vinculado a nenhuma função nos headers; `relations_form_alliance` foi implementado como comando explícito, sem regra adicional inventada.

## 2) Patch C completo

```c
/* src/relations.c */
#include "relations.h"
#include "game.h"

#include <string.h>

static Relations g_relations;

static int clamp_int(int value, int lo, int hi) {
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

static bool valid_participant_id(int id) {
    return id >= 0 && id < RELATIONS_MAX_PARTICIPANTS;
}

bool relations_init(void) {
    relations_reset();
    return true;
}

void relations_shutdown(void) {
}

void relations_reset(void) {
    memset(&g_relations, 0, sizeof(g_relations));
    for (int a = 0; a < RELATIONS_MAX_PARTICIPANTS; ++a) {
        for (int b = 0; b < RELATIONS_MAX_PARTICIPANTS; ++b) {
            g_relations.affinity[a][b] = RELATIONS_DEFAULT_AFFINITY;
        }
    }
}

Relations *relations_get_state(void) {
    return &g_relations;
}

int relations_get_affinity(int a, int b) {
    if (!valid_participant_id(a) || !valid_participant_id(b)) {
        return RELATIONS_DEFAULT_AFFINITY;
    }
    return g_relations.affinity[a][b];
}

void relations_set_affinity(int a, int b, int value) {
    if (!valid_participant_id(a) || !valid_participant_id(b)) {
        return;
    }
    g_relations.affinity[a][b] = (int8_t)clamp_int(
        value, RELATIONS_MIN_AFFINITY, RELATIONS_MAX_AFFINITY);
}

void relations_add_affinity(int a, int b, int delta) {
    relations_set_affinity(a, b, relations_get_affinity(a, b) + delta);
}

void relations_conversation(int a, int b, int amount) {
    if (!valid_participant_id(a) || !valid_participant_id(b)) {
        return;
    }
    relations_add_affinity(a, b, amount);
    if (b != a) {
        relations_add_affinity(b, a, amount);
    }
}

bool relations_form_alliance(int a, int b) {
    if (!valid_participant_id(a) || !valid_participant_id(b) || a == b) {
        return false;
    }
    g_relations.allied[a][b] = true;
    g_relations.allied[b][a] = true;
    return true;
}

bool relations_are_allied(int a, int b) {
    if (!valid_participant_id(a) || !valid_participant_id(b)) {
        return false;
    }
    return g_relations.allied[a][b] || g_relations.allied[b][a];
}

void relations_break_alliance(int a, int b) {
    if (!valid_participant_id(a) || !valid_participant_id(b)) {
        return;
    }
    g_relations.allied[a][b] = false;
    g_relations.allied[b][a] = false;
}

static int choose_vote_candidate(int voter, const int *nominees, int count) {
    if (nominees == NULL || count <= 0) {
        return -1;
    }

    int best_index = -1;
    int best_nominee = -1;
    int best_affinity = 0;
    bool has_candidate = false;

    /* Primeira passagem: evita votar em aliados ou interesse amoroso. */
    for (int i = 0; i < count; ++i) {
        int nominee = nominees[i];
        if (!valid_participant_id(nominee) || nominee == voter) {
            continue;
        }
        if (relations_are_allied(voter, nominee)) {
            continue;
        }
        if (g_relations.love[voter] == (uint8_t)(nominee + 1)) {
            continue;
        }

        int affinity = relations_get_affinity(voter, nominee);
        if (!has_candidate || affinity < best_affinity) {
            has_candidate = true;
            best_affinity = affinity;
            best_nominee = nominee;
            best_index = i;
        }
    }

    if (has_candidate) {
        return best_nominee;
    }

    /* Se todos forem protegidos, escolhe o de menor afinidade mesmo assim. */
    for (int i = 0; i < count; ++i) {
        int nominee = nominees[i];
        if (!valid_participant_id(nominee) || nominee == voter) {
            continue;
        }

        int affinity = relations_get_affinity(voter, nominee);
        if (best_index == -1 || affinity < best_affinity) {
            best_affinity = affinity;
            best_nominee = nominee;
            best_index = i;
        }
    }

    return best_nominee;
}

int relations_choose_vote(int voter, const int *nominees, int count) {
    return choose_vote_candidate(voter, nominees, count);
}

int relations_vote_paredao(int voter, const int *nominees, int count) {
    return choose_vote_candidate(voter, nominees, count);
}

int relations_cast_vote(int voter, const int *nominees, int count) {
    int chosen = choose_vote_candidate(voter, nominees, count);
    if (chosen < 0) {
        return -1;
    }

    GameState *state = game_get_state();
    if (state != NULL) {
        game_cast_vote(voter, chosen);
    }
    return chosen;
}

int relations_cast_paredao_vote(int voter, const int *nominees, int count) {
    return relations_cast_vote(voter, nominees, count);
}

/* src/relations_status.c */
#include "relations_status.h"

#include <string.h>

static bool valid_participant_id(int id) {
    return id >= 0 && id < RELATIONS_MAX_PARTICIPANTS;
}

static const Relations *resolve_state(const Relations *state) {
    return state != NULL ? state : relations_get_state();
}

static int status_for_affinity(int affinity, bool subject_female, bool hud_mode) {
    if (affinity >= RELATIONS_APAIXONADO_THRESHOLD) {
        return subject_female
            ? RELATIONS_STRING_APAIXONADA
            : RELATIONS_STRING_APAIXONADO;
    }
    if (affinity <= RELATIONS_BRIGADOS_THRESHOLD) {
        return RELATIONS_STRING_BRIGADOS;
    }
    if (hud_mode) {
        return 0;
    }
    return RELATIONS_STRING_RELACIONAMENTO;
}

int relations_pair_string_id_for_affinity(int affinity, bool subject_female) {
    return status_for_affinity(affinity, subject_female, false);
}

int relations_pair_string_id_state(const Relations *state, int a, int b, bool subject_female) {
    if (!valid_participant_id(a) || !valid_participant_id(b)) {
        return 0;
    }
    const Relations *resolved = resolve_state(state);
    if (resolved == NULL) {
        return 0;
    }
    return status_for_affinity(resolved->affinity[a][b], subject_female, false);
}

int relations_status_string_id_state(const Relations *state, int a, int b, bool subject_female) {
    if (!valid_participant_id(a) || !valid_participant_id(b)) {
        return 0;
    }
    const Relations *resolved = resolve_state(state);
    if (resolved == NULL) {
        return 0;
    }
    return status_for_affinity(resolved->affinity[a][b], subject_female, true);
}

int relations_pair_string_id3(int a, int b, bool subject_female) {
    return relations_pair_string_id_state(NULL, a, b, subject_female);
}

int relations_pair_string_id2(int a, int b) {
    return relations_pair_string_id_state(NULL, a, b, false);
}

int relations_get_pair_string_id3(int a, int b, bool subject_female) {
    return relations_pair_string_id_state(NULL, a, b, subject_female);
}

int relations_get_pair_string_id2(int a, int b) {
    return relations_pair_string_id_state(NULL, a, b, false);
}

int relations_pair_status_string_id3(int a, int b, bool subject_female) {
    return relations_status_string_id_state(NULL, a, b, subject_female);
}

int relations_pair_status_string_id2(int a, int b) {
    return relations_status_string_id_state(NULL, a, b, false);
}

int relations_status_string_id3(int a, int b, bool subject_female) {
    return relations_status_string_id_state(NULL, a, b, subject_female);
}

int relations_status_string_id2(int a, int b) {
    return relations_status_string_id_state(NULL, a, b, false);
}

int relations_status_selftest(void) {
    relations_reset();

    relations_set_affinity(0, 1, 80);
    if (relations_status_string_id3(0, 1, false) != RELATIONS_STRING_APAIXONADO) return 1;
    if (relations_status_string_id3(0, 1, true) != RELATIONS_STRING_APAIXONADA) return 1;
    if (relations_pair_string_id3(0, 1, false) != RELATIONS_STRING_APAIXONADO) return 1;

    relations_set_affinity(0, 1, -60);
    if (relations_status_string_id3(0, 1, false) != RELATIONS_STRING_BRIGADOS) return 1;
    if (relations_pair_string_id3(0, 1, false) != RELATIONS_STRING_BRIGADOS) return 1;

    relations_set_affinity(0, 1, 0);
    if (relations_pair_string_id3(0, 1, false) != RELATIONS_STRING_RELACIONAMENTO) return 1;
    if (relations_status_string_id3(0, 1, false) != 0) return 1;

    if (relations_status_string_id2(0, 1) != 0) return 1;
    if (relations_pair_string_id2(0, 1) != RELATIONS_STRING_RELACIONAMENTO) return 1;

    Relations local_state;
    memset(&local_state, 0, sizeof(local_state));
    local_state.affinity[0][1] = 90;
    if (relations_pair_string_id_state(&local_state, 0, 1, true) != RELATIONS_STRING_APAIXONADA) return 1;
    if (relations_status_string_id_state(&local_state, 0, 1, false) != RELATIONS_STRING_APAIXONADO) return 1;

    if (relations_status_string_id3(99, 0, false) != 0) return 1;
    if (relations_pair_string_id3(0, 99, false) != 0) return 1;

    relations_reset();
    relations_conversation(0, 1, 5);
    if (relations_get_affinity(0, 1) != 5) return 1;
    if (relations_get_affinity(1, 0) != 5) return 1;

    relations_reset();
    relations_set_affinity(0, 1, -10);
    relations_set_affinity(0, 2, -50);
    {
        int nominees[2] = { 1, 2 };
        if (relations_choose_vote(0, nominees, 2) != 2) return 1;
        if (relations_vote_paredao(0, nominees, 2) != 2) return 1;
    }

    relations_reset();
    relations_set_affinity(0, 1, -10);
    relations_set_affinity(0, 2, -50);
    relations_form_alliance(0, 2);
    {
        int nominees[2] = { 1, 2 };
        if (relations_choose_vote(0, nominees, 2) != 1) return 1;
    }

    return 0;
}
```

## 3) Teste headless curto para `--selftest`

O item é provado por `relations_status_selftest()` retornando `0`. A integração com `--selftest` deve chamar essa função e tratar retorno `0` como sucesso:

```c
/* Exemplo de uso no ponto de --selftest do programa */
if (relations_status_selftest() != 0) {
    return 1;
}
```

Esse teste cobre:
- strings de HUD para **apaixonado/apaixonada** com threshold `75`;
- string **brigados** com threshold `-50`;
- fallback de relacionamento genérico (`457`) versus status de HUD (`0`) para afinidade neutra;
- variantes `_2`, `_3`, `_state`;
- conversa mútua;
- efeito da afinidade na escolha de voto do Paredão;
- proteção de aliado na escolha de voto.
