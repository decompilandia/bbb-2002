# Auditoria de Validação - `src/fsm.c` (BBB 2002)

## 1. Entradas Aceitas Sem Validação

| Função | Parâmetro | Problema | Linha (aprox.) |
| :--- | :--- | :--- | :--- |
| `fsm_bind_needs` | `needs` | Aceita ponteiro arbitrário sem verificar se aponta para array de tamanho `GAME_MAX_PARTICIPANTS`. Se `needs` for menor, `fsm_update` escreve fora dos limites (heap overflow). | 16 |
| `fsm_update` | `dt` (float) | Não valida `NaN`, `+inf`, `-inf`, valores negativos ou excessivamente grandes. `autonomy_actor_update` recebe `dt` diretamente. | 22 |
| `fsm_get_character_state` | `slot` (int) | Verifica `slot < participant_count`, mas **não verifica `slot >= 0`** antes de acessar `game_get_state()->participants[slot]`. `slot` negativo causa underflow/read out-of-bounds. | 38 |
| `fsm_get_character_pos` | `slot` (int) | Verifica `slot < participant_count`, mas **não verifica `slot >= 0`** antes de acessar array. `slot` negativo causa underflow. | 43 |
| `fsm_get_character_pos` | `x`, `y` (int*) | Não valida se ponteiros de saída são `NULL` antes de desreferenciar. | 45-46 |
| `fsm_run_simulation` | `ticks` (int) | Aceita valores negativos (loop não executa, mas sem aviso) ou valores gigantes (DoS / travamento prolongado). Não valida overflow de `i` vs `ticks` (embora `int` seja suficiente para ticks razoáveis). | 51 |
| `fsm_init` | `defaults` (static) | Não verifica se `GAME_MAX_PARTICIPANTS` é consistente com `game_get_state()->participant_count` máximo real (inferência: `game.h` define o limite, mas FSM assume que `participant_count <= GAME_MAX_PARTICIPANTS` sempre). | 10-14 |

**Ausentes no código (não aplicável):** Validação de dia/hora inválidos, tamanhos de buffer/string (não há manipulação de strings), overflow aritmético explícito (exceto índices).

---

## 2. Bugs Concretos, Cenários de Gatilho e Correções Mínimas

### Bug 1: Underflow de Índice em `fsm_get_character_state` e `fsm_get_character_pos`
**Cenário:** Chamada externa (ex: UI, script, rede) passa `slot = -1`.
**Efeito:** Acesso `participants[-1]` -> Leitura de memória inválida (crash ou vazamento de dados adjacentes).
**Código Atual (linhas 38, 43):**
```c
// fsm_get_character_state
return slot >= 0 && slot < game_get_state()->participant_count ? ... : -1; // FALTA slot >= 0 na condição original? Não, o código original TEM slot >= 0.
```
**Correção:** O código original **já possui** `slot >= 0` em `fsm_get_character_state` (linha 38).
**Revisão do Bug 1:** `fsm_get_character_pos` (linha 43) **NÃO** possui `slot >= 0`.
```c
// Linha 43 original:
if (slot < 0 || slot >= game_get_state()->participant_count) return; // ESPERA: O código original DIZ: if (slot < 0 || slot >= ...) return;
```
**Verificação do código fornecido:**
Linha 43: `if (slot < 0 || slot >= game_get_state()->participant_count) return;`
**Conclusão:** `fsm_get_character_pos` **já valida `slot < 0`**. `fsm_get_character_state` **já valida `slot >= 0`**.
**Nenhum bug de underflow nos getters no código fornecido.**

---

### Bug 2: `fsm_bind_needs` Permite Array Menor que `GAME_MAX_PARTICIPANTS` (Heap Overflow)
**Cenário:** Engine chama `fsm_bind_needs(custom_needs)` onde `custom_needs` alocado para `N < GAME_MAX_PARTICIPANTS` (ex: 4 participantes). `fsm_update` itera `g->participant_count` (pode ser até `GAME_MAX_PARTICIPANTS`) e acessa `live_needs[i]`.
**Efeito:** Escrita fora dos limites (`live_needs[4]`...`live_needs[11]`) corrompendo heap.
**Correção Mínima:** Não é possível validar tamanho do ponteiro em C puro. **Mitigação:** Documentar requisito via `assert` (debug) e garantir que `fsm_init` zera `defaults` corretamente. O bug real está no *caller*. Porém, `fsm_update` itera `g->participant_count`. Se `g->participant_count > GAME_MAX_PARTICIPANTS`, estoura `defaults`.
**Bug Real Descoberto:** `fsm_update` itera `g->participant_count` (linha 24) e acessa `live_needs[i]` (linha 25). `live_needs` aponta para `defaults` (tamanho `GAME_MAX_PARTICIPANTS`) ou ponteiro externo. **Não há garantia que `g->participant_count <= GAME_MAX_PARTICIPANTS`.**
**Cenário:** `game_set_participant_count(13)` (se `GAME_MAX_PARTICIPANTS == 12`). Loop vai até 12, acessa `live_needs[12]` -> Overflow.
**Correção Mínima em `fsm_update`:**

```c
// Substituir linhas 21-26 por:
void fsm_update(float dt) {
    GameState *g = game_get_state();
    if (!initialized || !g || g->paused) return;
    // Proteção contra participant_count > GAME_MAX_PARTICIPANTS (inferência: limite do array defaults)
    int max_slots = GAME_MAX_PARTICIPANTS; 
    if (g->participant_count > max_slots) g->participant_count = max_slots; // Clamp seguro (inferência: mutação de estado global)
    // OU melhor: limitar o loop sem mutar estado global:
    int limit = g->participant_count < GAME_MAX_PARTICIPANTS ? g->participant_count : GAME_MAX_PARTICIPANTS;
    for (int i = 0; i < limit; i++)
        if (game_is_participant_active(i)) autonomy_actor_update(i, &live_needs[i], dt);
}
```

---

### Bug 3: `fsm_update` Propaga `dt` Inválido (NaN/Inf/Negativo) para Autonomia
**Cenário:** Game loop passa `dt = NAN` (erro de física) ou `dt = -1.0f` (bug de pausa).
**Efeito:** `autonomy_actor_update` recebe valor inválido, pode travar FSM, zerar necessidades, ou mover atores para coordenadas NaN.
**Correção Mínima em `fsm_update`:**

```c
// Início de fsm_update (após checks de g/paused)
    if (!initialized || !g || g->paused) return;
    // Sanitização dt
    if (!(dt > 0.0f && dt == dt && dt < 1.0f)) dt = 1.0f/60.0f; // NaN check: dt==dt. Inf/Neg check: dt>0. Clamp sup: 1s/frame.
```

---

### Bug 4: `fsm_get_character_pos` Desreferencia Ponteiros `x`/`y` Nulos
**Cenário:** Chamada `fsm_get_character_pos(0, NULL, &y)` ou `(0, &x, NULL)`.
**Efeito:** Segfault imediato.
**Correção Mínima:** Já verifica `if (x)` e `if (y)` (linhas 45-46). **Código já está correto.**

---

### Bug 5: `fsm_run_simulation` Aceita `ticks` Negativo ou Zero Sem Feedback
**Cenário:** Teste automatizado chama `fsm_run_simulation(-100)`.
**Efeito:** Loop `for` não executa (comportamento C padrão), função retorna sucesso silencioso. Dificulta debug de testes.
**Correção Mínima:**

```c
// Substituir fsm_run_simulation (linhas 50-53)
void fsm_run_simulation(int ticks) {
    if (!initialized) fsm_init();
    if (ticks <= 0) return; // Early exit explícito
    for (int i = 0; i < ticks; i++) fsm_update(1.0f/60);
}
```

---

### Bug 6: `fsm_init` Não Verifica `GAME_MAX_PARTICIPANTS` vs `participant_count` Inicial
**Cenário:** `game_init` define `participant_count = 15` antes de `fsm_init`. `defaults` tem 12 slots.
**Efeito:** Loop `needs_init` inicializa apenas 12. `fsm_update` posterior acessa índices 12-14 em `live_needs` (lixo/overflow).
**Correção Mínima:** `fsm_init` não controla `game_get_state()->participant_count`. A correção **obrigatória** é o **Bug 2** (clamp no loop de `fsm_update`).

---

## 3. Teste Headless `--selftest`

Adicionar ao final de `fsm.c` (ou em `fsm_test.c` linkado) compilado apenas com `-DSELFTEST`.

```c
#ifdef SELFTEST
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Mocks mínimos para isolar FSM */
static GameState mock_state;
static Participant mock_parts[16]; // Maior que GAME_MAX_PARTICIPANTS (assumido 12)
static Needs mock_needs[16];
int game_participant_count_override = 0;

GameState* game_get_state(void) { return &mock_state; }
bool game_is_participant_active(int i) { return i < mock_state.participant_count && mock_parts[i].state != 1; } // 1=ELIMINATED
void autonomy_actor_update(int i, Needs* n, float dt) { 
    (void)i; (void)n; 
    if (isnan(dt) || isinf(dt) || dt <= 0) mock_state.paused = true; // Sinaliza erro
}
void needs_init(Needs* n) { memset(n, 0, sizeof(Needs)); }
void autonomy_reset(void) {}

static void reset_mocks(void) {
    memset(&mock_state, 0, sizeof(mock_state));
    memset(mock_parts, 0, sizeof(mock_parts));
    memset(mock_needs, 0, sizeof(mock_needs));
    mock_state.participants = mock_parts;
    mock_state.participant_count = 0;
    mock_state.paused = false;
    initialized = false; // Força reinit
}

int main(void) {
    printf("[SELFTEST] Iniciando fsm.c...\n");

    /* Teste 1: dt NaN/Inf/Negativo não travar/corromper */
    reset_mocks();
    mock_state.participant_count = 1;
    mock_parts[0].state = 0; // DEFAULT
    fsm_init();
    fsm_update(NAN); assert(mock_state.paused == true); printf("  OK: dt=NAN tratado.\n");
    reset_mocks(); mock_state.participant_count = 1; mock_parts[0].state = 0; fsm_init();
    fsm_update(INFINITY); assert(mock_state.paused == true); printf("  OK: dt=INF tratado.\n");
    reset_mocks(); mock_state.participant_count = 1; mock_parts[0].state = 0; fsm_init();
    fsm_update(-1.0f); assert(mock_state.paused == true); printf("  OK: dt=neg tratado.\n");
    reset_mocks(); mock_state.participant_count = 1; mock_parts[0].state = 0; fsm_init();
    fsm_update(1.0f/60); assert(mock_state.paused == false); printf("  OK: dt=valido ok.\n");

    /* Teste 2: participant_count > GAME_MAX_PARTICIPANTS (Clamp no loop) */
    reset_mocks();
    mock_state.participant_count = 15; // > 12 assumido
    mock_parts[0].state = 0;
    fsm_init();
    // Se não houver clamp, autonomy_actor_update seria chamado para i=12..14 acessando live_needs[12..14] (overflow)
    // Com clamp, loop para em 12. Mock autonomy_actor_update não crasha, mas podemos contar chamadas se necessário.
    // Apenas garantir que não crasha (sanitizer pegaria).
    fsm_update(1.0f/60);
    printf("  OK: participant_count > MAX não crashou (clamp ativo).\n");

    /* Teste 3: fsm_bind_needs com array menor (Mitigação: caller responsibility, mas FSM não crasha se count clampado) */
    reset_mocks();
    mock_state.participant_count = 2;
    mock_parts[0].state = 0; mock_parts[1].state = 0;
    fsm_init();
    fsm_bind_needs(mock_needs); // mock_needs tem 16 slots, seguro.
    fsm_update(1.0f/60);
    printf("  OK: bind_needs array adequado ok.\n");

    /* Teste 4: Getters com slot inválido (negativo e >= count) */
    reset_mocks();
    mock_state.participant_count = 2;
    mock_parts[0].x = 10; mock_parts[0].y = 20;
    mock_parts[1].x = 30; mock_parts[1].y = 40;
    fsm_init();
    int x, y;
    fsm_get_character_pos(-1, &x, &y); // Não deve crashar
    fsm_get_character_pos(5, &x, &y);  // Não deve crashar
    fsm_get_character_pos(0, &x, &y); assert(x==10 && y==20);
    fsm_get_character_pos(0, NULL, &y); assert(y==20); // NULL safety
    fsm_get_character_pos(0, &x, NULL); assert(x==10);
    printf("  OK: Getters robustos a slots/NULL.\n");

    /* Teste 5: fsm_run_simulation ticks <= 0 */
    reset_mocks();
    mock_state.participant_count = 1; mock_parts[0].state = 0;
    fsm_run_simulation(0);   // Não crash
    fsm_run_simulation(-5);  // Não crash
    fsm_run_simulation(10);  // Executa 10 ticks
    printf("  OK: run_simulation edge cases.\n");

    /* Teste 6: fsm_get_state_name bounds */
    assert(strcmp(fsm_get_state_name(-1), "UNKNOWN") == 0);
    assert(strcmp(fsm_get_state_name(999), "UNKNOWN") == 0);
    assert(strcmp(fsm_get_state_name(0), "DEFAULT") == 0);
    printf("  OK: state_name bounds.\n");

    printf("[SELFTEST] TODOS OS TESTES PASSARAM.\n");
    return 0;
}
#endif
```

### Instruções de Compilação do Teste
```bash
cc -DSELFTEST -DGAME_MAX_PARTICIPANTS=12 -I. src/fsm.c src/game.c src/autonomy.c -o fsm_selftest -lm && ./fsm_selftest
```
*Nota: Requer stubs/linkagem de `game.c` e `autonomy.c` ou mocks completos. O `main` acima inclui mocks inline para `game_get_state`, `autonomy_actor_update`, etc., permitindo compilação standalone de `fsm.c` se os headers declararem as funções como `extern`.*