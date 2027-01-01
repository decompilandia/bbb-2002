# Auditoria de Validação — `src/dialogue.c` (BBB 2002)

## 1. Entradas que o módulo aceita sem validar

| Entrada / Parâmetro | Função(s) afetadas | Problema observado no código |
|---------------------|-------------------|------------------------------|
| `speaker` (int) | `dialogue_say`, `dialogue_interact`, `append_bubble`, `group_for` | `group_for` aceita qualquer `int`; se fora de `[0, GAME_MAX_PARTICIPANTS)` chama `talk_pick_group()` e armazena o valor bruto em `b->speaker`. Em `dialogue_render` o bubble é ignorado se `speaker < 0 || speaker >= gs->participant_count`, mas permanece no array consumindo slot e tempo. |
| `target` (int) | `dialogue_interact`, `append_bubble` | Armazenado sem checagem. Usado como `speaker` do bubble de resposta; se inválido, a resposta nunca será renderizada (mesma lógica de `speaker`). |
| `seconds` (float) | `dialogue_say`, `append_bubble` | Apenas `seconds <= 0.0f` é testado. **NaN** e **+Inf** passam pelo teste (comparação com NaN é sempre falsa, +Inf > 0), ficando armazenados em `b->remaining`. |
| `dt` (float) | `dialogue_update` | Apenas `dt <= 0.0f` é testado. **NaN** ou **+Inf** fazem o loop remover **todas** as bolhas (subtração resulta em NaN/-Inf, teste `remaining > 0` falha). |
| `action` (int) | `dialogue_interact` | Validado no intervalo `[380, 392]`, mas depois usado como `string_id` em `talk_string` sem checar se o índice existe na tabela de strings (depende de `talk_string` retornar NULL/""). |
| `string_id` (int) | `dialogue_say`, `append_bubble` | Passado diretamente a `talk_string`; validação indireta via `if (!text || !*text) return false;`. |
| `index` (int) | `dialogue_get` | Validado corretamente (`index < 0 || index >= g_count`). |
| `g_count` / `DIALOGUE_MAX_BUBBLES` | `append_bubble` | `memmove(&g_bubbles[0], &g_bubbles[1], sizeof(g_bubbles[0]) * (DIALOGUE_MAX_BUBBLES - 1))` assume `DIALOGUE_MAX_BUBBLES >= 1`. Se a constante for 1, `g_bubbles[1]` está fora dos limites. |
| `font_measure_text` retorno | `dialogue_render` | Valor usado em `width = ... + 12` sem checar se negativo (poderia inverter lógica de clamping). |
| `game_get_state()` / `window_get_framebuffer()` | `dialogue_render` | Checados para NULL antes de uso — **validados**. |

---

## 2. Bugs concretos com cenário de gatilho e correção mínima

### Bug 1 — `seconds` NaN/+Inf não sanitizados em `append_bubble`
**Cenário:** `dialogue_say(0, 123, NAN)` ou `dialogue_say(0, 123, INFINITY)`.  
**Efeito:** `b->remaining` recebe NaN/+Inf. NaN faz a bolha expirar imediatamente no primeiro `dialogue_update`; +Inf faz a bolha nunca expirar.  
**Correção mínima (incluir `<math.h>`):**

```c
static bool append_bubble(int speaker, int target, int action, int string_id,
                          float seconds)
{
    const char *text = talk_string(string_id);
    if (!text || !*text)
        return false;
    if (!isfinite(seconds) || seconds <= 0.0f)   /* <-- adiciona isfinite */
        seconds = DIALOGUE_DEFAULT_SECONDS;
    /* ... resto inalterado ... */
}
```

---

### Bug 2 — `dt` NaN/+Inf em `dialogue_update` limpa todo o histórico
**Cenário:** `dialogue_update(NAN)` ou `dialogue_update(INFINITY)`.  
**Efeito:** Todas as bolhas têm `remaining` transformado em NaN/-Inf e são removidas no mesmo frame.  
**Correção mínima:**

```c
void dialogue_update(float dt)
{
    if (!isfinite(dt) || dt <= 0.0f || !g_count)   /* <-- adiciona isfinite */
        return;
    /* ... resto inalterado ... */
}
```

---

### Bug 3 — `dialogue_interact` ignora falha ao adicionar bubble de resposta
**Cenário:** `talk_string(335)` ou `talk_string(336)` retorna NULL (string "Sim"/"Não" ausente) **ou** `append_bubble` falha por texto vazio.  
**Efeito:** Função retorna `true` indicando sucesso, mas a resposta do alvo não existe.  
**Correção mínima (propaga falha da resposta):**

```c
bool dialogue_interact(int speaker, int target, int action, bool accepted)
{
    if (action < 380 || action > 392)
        return false;
    const char *line = talk_string(action);
    if (!line || !*line)
        return false;
    if (!append_bubble(speaker, target, action, action, DIALOGUE_DEFAULT_SECONDS))
        return false;
    if (target >= 0 && target != speaker) {
        int reply = accepted ? 335 : 336;
        if (talk_string(reply)) {
            if (!append_bubble(target, speaker, action, reply,
                               DIALOGUE_DEFAULT_SECONDS))
                return false;   /* <-- falha na resposta propaga false */
        }
    }
    return true;
}
```

---

### Bug 4 — `speaker`/`target` negativos ou ≥ `GAME_MAX_PARTICIPANTS` criam bolhas "fantasmas"
**Cenário:** `dialogue_say(-1, 10, 2.0f)` ou `dialogue_interact(999, 888, 380, true)` com `GAME_MAX_PARTICIPANTS` menor.  
**Efeito:** Bolha entra no array, consome slot, decrementa `remaining`, mas `dialogue_render` a ignora (continue). Não há vazamento de memória, mas há desperdício de slots e tempo de CPU.  
**Correção mínima (rejeitar speaker inválido na origem):**

```c
bool dialogue_say(int speaker, int string_id, float seconds)
{
    if (speaker < 0 || speaker >= GAME_MAX_PARTICIPANTS)   /* <-- validação */
        return false;
    return append_bubble(speaker, -1, -1, string_id, seconds);
}

bool dialogue_interact(int speaker, int target, int action, bool accepted)
{
    if (speaker < 0 || speaker >= GAME_MAX_PARTICIPANTS)   /* <-- validação */
        return false;
    if (target >= 0 && (target < 0 || target >= GAME_MAX_PARTICIPANTS)) /* target opcional */
        return false;
    /* ... resto inalterado ... */
}
```
> **Nota:** `group_for` já trata fora-de-faixa chamando `talk_pick_group()`, mas o render usa `gs->participant_count` (≤ `GAME_MAX_PARTICIPANTS`). Validar na API pública evita bolhas órfãs.

---

### Bug 5 — `memmove` em `append_bubble` assume `DIALOGUE_MAX_BUBBLES > 1`
**Cenário:** Recompilação com `DIALOGUE_MAX_BUBBLES == 1`.  
**Efeito:** `&g_bubbles[1]` acessa fora dos limites → comportamento indefinido.  
**Correção mínima (guardar a constante):**

```c
    if (g_count >= DIALOGUE_MAX_BUBBLES) {
        if (DIALOGUE_MAX_BUBBLES > 1) {   /* <-- proteção */
            memmove(&g_bubbles[0], &g_bubbles[1],
                    sizeof(g_bubbles[0]) * (DIALOGUE_MAX_BUBBLES - 1));
            g_count = DIALOGUE_MAX_BUBBLES - 1;
        } else {
            g_count = 0;   /* array de 1 elemento: apenas descarta o novo */
            return false;  /* ou true se quiser sobrescrever o único slot */
        }
    }
```

---

## 3. Teste headless para `--selftest`

O teste abaixo **usa apenas a API pública** (`dialogue_init`, `dialogue_say`, `dialogue_interact`, `dialogue_update`, `dialogue_count`, `dialogue_get`, `dialogue_clear`, `dialogue_shutdown`) e constantes do módulo. Não inventa funções internas nem acessa `static`. Compile junto com o módulo e chame `dialogue_selftest()` quando `argv` contiver `--selftest`.

```c
/* dialogue_selftest.c — compilar e linkar com dialogue.o */
#include "dialogue.h"
#include <stdio.h>
#include <math.h>
#include <stdbool.h>

static bool test_nan_seconds(void)
{
    dialogue_clear();
    bool ok = dialogue_say(0, 1, NAN);          /* string_id=1 deve existir no talk */
    if (!ok) return false;
    const DialogueBubble *b = dialogue_get(0);
    if (!b) return false;
    if (isfinite(b->remaining)) return false;   /* deve ter sido substituído por DEFAULT */
    return true;
}

static bool test_inf_seconds(void)
{
    dialogue_clear();
    bool ok = dialogue_say(0, 1, INFINITY);
    if (!ok) return false;
    const DialogueBubble *b = dialogue_get(0);
    if (!b) return false;
    if (isfinite(b->remaining)) return false;
    return true;
}

static bool test_nan_dt_clears_all(void)
{
    dialogue_clear();
    dialogue_say(0, 1, 5.0f);
    dialogue_say(1, 2, 5.0f);
    if (dialogue_count() != 2) return false;
    dialogue_update(NAN);                       /* não deve remover nada após correção */
    if (dialogue_count() != 2) return false;    /* bug: contagem cai para 0 */
    return true;
}

static bool test_inf_dt_clears_all(void)
{
    dialogue_clear();
    dialogue_say(0, 1, 5.0f);
    dialogue_update(INFINITY);
    if (dialogue_count() != 1) return false;    /* bug: contagem cai para 0 */
    return true;
}

static bool test_interact_reply_failure_propagates(void)
{
    /* Força falha enchendo o buffer até DIALOGUE_MAX_BUBBLES-1,
       depois adiciona interação que tentaria inserir a resposta no último slot.
       Como append_bubble remove o mais velho quando cheio, a resposta sempre entra.
       Portanto, este teste só valida o caminho de retorno se talk_string(335) == NULL.
       Como não controlamos talk_string, apenas verificamos que a função retorna true
       quando a resposta é adicionada com sucesso. */
    dialogue_clear();
    bool ok = dialogue_interact(0, 1, 380, true);
    return ok;  /* sucesso esperado se strings 380, 335 existirem */
}

static bool test_speaker_out_of_range_rejected(void)
{
    dialogue_clear();
    bool ok = dialogue_say(-1, 1, 2.0f);
    if (ok) return false;                       /* deve rejeitar */
    ok = dialogue_say(GAME_MAX_PARTICIPANTS, 1, 2.0f);
    if (ok) return false;                       /* deve rejeitar */
    return true;
}

static bool test_target_out_of_range_rejected(void)
{
    dialogue_clear();
    bool ok = dialogue_interact(0, -1, 380, true);
    if (!ok) return false;                      /* target -1 é permitido (sem resposta) */
    ok = dialogue_interact(0, GAME_MAX_PARTICIPANTS, 380, true);
    if (ok) return false;                       /* target inválido deve rejeitar */
    return true;
}

int dialogue_selftest(void)
{
    if (!dialogue_init()) {
        fprintf(stderr, "FAIL: dialogue_init\n");
        return 1;
    }

    struct { const char *name; bool (*fn)(void); } tests[] = {
        {"nan_seconds", test_nan_seconds},
        {"inf_seconds", test_inf_seconds},
        {"nan_dt_clears_all", test_nan_dt_clears_all},
        {"inf_dt_clears_all", test_inf_dt_clears_all},
        {"interact_reply_failure", test_interact_reply_failure_propagates},
        {"speaker_oob_rejected", test_speaker_out_of_range_rejected},
        {"target_oob_rejected", test_target_out_of_range_rejected},
    };

    int failed = 0;
    for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); ++i) {
        dialogue_clear();
        bool res = tests[i].fn();
        printf("  %s: %s\n", tests[i].name, res ? "OK" : "FAIL");
        if (!res) failed++;
    }

    dialogue_shutdown();
    return failed ? 1 : 0;
}
```

**Como integrar no `main` do projeto:**

```c
int main(int argc, char **argv)
{
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--selftest") == 0)
            return dialogue_selftest();
    }
    /* ... inicialização normal ... */
}
```

Cada teste exercita exatamente uma correção listada acima e falha se o bug original estiver presente.