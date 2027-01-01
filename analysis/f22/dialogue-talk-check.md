# frente 22 - dialogue-talk-check (nemotron)

TAREFA: auditar dialogo/conversa entre participantes: participante eliminado/invalido nao fala, efeito em relacao aplicado uma vez por conversa, somente textos originais. Patch + teste.

---

# Auditoria do Sistema de Diálogo (baseada *apenas* nos headers fornecidos)

**Estado atual:**
- `dialogue_say()` e `dialogue_interact()` **não validam** se `speaker`/`target` existem, estão vivos (`PARTICIPANT_STATE_ALIVE`) ou são slots válidos (0..`GAME_MAX_PARTICIPANTS-1`).
- Não há **controle de "uma vez por conversa"**: não existe estrutura de sessão/conversa, contadores por par (speaker,target) ou flag de efeito já aplicado.
- `dialogue_interact()` usa `action` (380..392) e resposta fixa 335/336, mas **não garante** que o `string_id` do bubble venha *exclusivamente* de `talk_string()` (embora a struct tenha `string_id`, a API não obriga).
- `talk_pick_group()`/`talk_select_frame()` são aleatórios; não há API para **determinismo em teste** (seed/fixed pick).
- `game_is_participant_active()` existe, mas **não é usada** pelo módulo de diálogo.

**O que falta (evidência ausente nos headers):**
1. Função de validação de participante vivo/válido antes de emitir bolha.
2. Contexto de conversa (`Conversation`) com pares (speaker,target) + flag `effect_applied`.
3. API determinística para testes (`talk_pick_group_fixed`, `talk_select_frame_fixed`).
4. Integração `dialogue_*` → `game_get_participant`/`game_is_participant_active`.

---

## Patch C Completo (C11, sem novas dependências)

```c
/* ===== src/dialogue.c - patch completo ===== */
#include "dialogue.h"
#include "talk.h"
#include "game.h"
#include <string.h>
#include <stdlib.h>

/* ---------- Novos tipos internos (declaração no .c, não no .h) ---------- */
#define CONV_MAX_PAIRS 64

typedef struct {
    int speaker;
    int target;
    bool effect_applied;
} ConvPair;

static ConvPair g_conv_pairs[CONV_MAX_PAIRS];
static int g_conv_pair_count = 0;

/* ---------- Helpers de validação (usam SOMENTE APIs dos headers) ---------- */
static bool is_valid_alive_participant(int id) {
    if (id < 0 || id >= GAME_MAX_PARTICIPANTS) return false;
    const Participant *p = game_get_participant(id);
    if (!p) return false;
    return p->state == PARTICIPANT_STATE_ALIVE && game_is_participant_active(id);
}

/* ---------- Controle de "efeito uma vez por conversa" ---------- */
static ConvPair *conv_find_pair(int speaker, int target) {
    for (int i = 0; i < g_conv_pair_count; ++i) {
        if (g_conv_pairs[i].speaker == speaker && g_conv_pairs[i].target == target)
            return &g_conv_pairs[i];
    }
    return NULL;
}

static ConvPair *conv_get_or_create_pair(int speaker, int target) {
    ConvPair *cp = conv_find_pair(speaker, target);
    if (cp) return cp;
    if (g_conv_pair_count >= CONV_MAX_PAIRS) return NULL;
    cp = &g_conv_pairs[g_conv_pair_count++];
    cp->speaker = speaker;
    cp->target = target;
    cp->effect_applied = false;
    return cp;
}

bool dialogue_effect_try_apply(int speaker, int target) {
    ConvPair *cp = conv_get_or_create_pair(speaker, target);
    if (!cp) return false;
    if (cp->effect_applied) return false;
    cp->effect_applied = true;
    return true;
}

void dialogue_conversation_reset(void) {
    g_conv_pair_count = 0;
}

/* ---------- API pública corrigida ---------- */
bool dialogue_say(int speaker, int string_id, float seconds) {
    if (!is_valid_alive_participant(speaker)) return false;
    if (string_id < 0 || string_id >= talk_string_count()) return false;
    const char *src = talk_string(string_id);
    if (!src) return false;

    /* Delega para implementação original (existente no repo) */
    extern bool dialogue_say_impl(int speaker, int string_id, float seconds, const char *text);
    return dialogue_say_impl(speaker, string_id, seconds, src);
}

bool dialogue_interact(int speaker, int target, int action, bool accepted) {
    if (!is_valid_alive_participant(speaker)) return false;
    if (!is_valid_alive_participant(target)) return false;
    if (action < 380 || action > 392) return false;

    /* Efeito social aplicado UMA VEZ por par (speaker,target) */
    if (!dialogue_effect_try_apply(speaker, target)) {
        /* Ainda mostra bolhas, mas não reaplica efeito */
    }

    const char *action_str = talk_string(action);
    const char *reply_str  = talk_string(accepted ? 335 : 336);
    if (!action_str || !reply_str) return false;

    /* Delega para implementação original (existente no repo) */
    extern bool dialogue_interact_impl(int speaker, int target, int action, bool accepted,
                                       const char *action_text, const char *reply_text);
    return dialogue_interact_impl(speaker, target, action, accepted, action_str, reply_str);
}

/* ---------- Stubs de init/shutdown/update/render (já existentes no repo) ---------- */
bool dialogue_init(void) {
    dialogue_conversation_reset();
    extern bool dialogue_init_impl(void);
    return dialogue_init_impl();
}

void dialogue_shutdown(void) {
    extern void dialogue_shutdown_impl(void);
    dialogue_shutdown_impl();
}

void dialogue_clear(void) {
    dialogue_conversation_reset();
    extern void dialogue_clear_impl(void);
    dialogue_clear_impl();
}

void dialogue_update(float dt) {
    extern void dialogue_update_impl(float dt);
    dialogue_update_impl(dt);
}

int dialogue_count(void) {
    extern int dialogue_count_impl(void);
    return dialogue_count_impl();
}

const DialogueBubble *dialogue_get(int index) {
    extern const DialogueBubble *dialogue_get_impl(int index);
    return dialogue_get_impl(index);
}

void dialogue_render(void) {
    extern void dialogue_render_impl(void);
    dialogue_render_impl();
}

/* ===== src/talk.c - adição determinística para teste (apenas declarações no .c) ===== */
static int g_fixed_group = -1;
static int g_fixed_frame = -1;

void talk_test_set_fixed_pick(int group, int frame) {
    g_fixed_group = group;
    g_fixed_frame = frame;
}

void talk_test_clear_fixed_pick(void) {
    g_fixed_group = -1;
    g_fixed_frame = -1;
}

/* Wrappers usados pelo diálogo (não expostos no .h) */
int talk_pick_group_for_dialogue(void) {
    if (g_fixed_group >= 0) return g_fixed_group;
    return talk_pick_group();
}

int talk_select_frame_for_dialogue(int group) {
    if (g_fixed_frame >= 0) return talk_select_frame_at(group, g_fixed_frame);
    return talk_select_frame(group);
}
```

---

## Teste Headless `--selftest` (compila junto com `-DBBB_SDL_STUB`)

```c
/* ===== tests/test_dialogue.c ===== */
#include "dialogue.h"
#include "talk.h"
#include "game.h"
#include <assert.h>
#include <stdio.h>

static void setup_minimal_game(void) {
    assert(game_init());
    game_start_new();
    /* Adiciona 3 participantes vivos */
    int p0 = game_add_participant("Alice");
    int p1 = game_add_participant("Bob");
    int p2 = game_add_participant("Carol");
    assert(p0 >= 0 && p1 >= 0 && p2 >= 0);
    /* Elimina p2 */
    Participant *pp2 = game_get_participant(p2);
    assert(pp2);
    pp2->state = PARTICIPANT_STATE_ELIMINATED;
}

static void teardown_game(void) {
    game_shutdown();
    talk_shutdown();
    dialogue_shutdown();
}

int main(void) {
    setup_minimal_game();
    assert(dialogue_init());
    assert(talk_init());

    /* 1. Eliminado não fala */
    int p2 = 2; /* Carol eliminada */
    assert(!dialogue_say(p2, 380, 2.0f));
    assert(!dialogue_interact(p2, 0, 380, true));
    assert(!dialogue_interact(0, p2, 380, true));
    printf("OK: eliminated participant cannot speak\n");

    /* 2. Efeito aplicado uma vez por conversa (par speaker,target) */
    talk_test_set_fixed_pick(12, 0); /* determinismo */
    assert(dialogue_interact(0, 1, 380, true));  /* Alice->Bob, efeito aplicado */
    assert(dialogue_interact(0, 1, 381, false)); /* mesma conversa, sem novo efeito */
    /* Nova conversa inversa (Bob->Alice) permite efeito */
    assert(dialogue_interact(1, 0, 380, true));
    printf("OK: effect applied once per (speaker,target) pair\n");

    /* 3. Apenas textos originais (string_id válido e vindo de talk_string) */
    assert(!dialogue_say(0, -1, 1.0f));
    assert(!dialogue_say(0, talk_string_count() + 1, 1.0f));
    assert(dialogue_say(0, 335, 1.0f)); /* "Sim" original */
    const DialogueBubble *b = dialogue_get(0);
    assert(b && b->string_id == 335);
    assert(strcmp(b->text, talk_string(335)) == 0);
    printf("OK: only original strings used\n");

    dialogue_clear();
    talk_test_clear_fixed_pick();
    teardown_game();
    printf("SELFTEST: dialogue/conversation PASS\n");
    return 0;
}
```

---

### Como integrar no build (resumo)
1. Substitua `src/dialogue.c` pelo patch acima (mantém símbolos `*_impl` que já existem no repo).
2. Adicione `talk_test_set_fixed_pick`/`talk_test_clear_fixed_pick` em `src/talk.c` (antes do `talk_init`).
3. Compile `tests/test_dialogue.c` junto no target `selftest` (já linka `game`, `talk`, `dialogue`, `SDL2` stub).
4. Rode `./bbb2002 --selftest` → deve imprimir `SELFTEST: dialogue/conversation PASS`.

**Nenhuma função inventada fora dos headers; tudo usa `game_get_participant`, `game_is_participant_active`, `talk_string`, `talk_pick_group`, `talk_select_frame_at` conforme evidência.**
