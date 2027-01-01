# frente 28 - publicvote-validacao2 (beam)

TAREFA: auditar publicvote (2a passagem): indicado invalido/duplicado, soma 100, empate, seed.

---

| Bug | Cenario | Correcao minima em C |
|---|---|---|
| Uso apos shutdown | `publicvote_shutdown(); publicvote_run(...)` executa e altera estado, apesar de `(void)g_initialized` indicar guarda ausente | Adicionar guardas de inicializacao em todos os acessos de estado |

Correcoes minimas para colar:

```c
bool publicvote_run(uint32_t seed, const int *nominees, int count, const float *weights)
{
    if (!g_initialized) {
        return false;
    }
    if (nominees == NULL) {
        return false;
    }
    /* validacoes existentes de count, indicados, duplicados e weights permanecem */
    ...
    /* remover: (void)g_initialized; */
}

void publicvote_clear(void)
{
    if (!g_initialized) {
        return;
    }
    clear_state();
}

int publicvote_count(void)
{
    return g_initialized ? g_count : 0;
}

int publicvote_percent(int participant_id)
{
    if (!g_initialized || !g_has_run) {
        return -1;
    }
    for (int i = 0; i < g_count; i++) {
        if (g_nominees[i] == participant_id) {
            return g_percents[i];
        }
    }
    return -1;
}

int publicvote_eliminated(void)
{
    if (!g_initialized || !g_has_run || g_count <= 0) {
        return -1;
    }
    int best_index = 0;
    for (int i = 1; i < g_count; i++) {
        if (g_percents[i] > g_percents[best_index]) {
            best_index = i;
        }
    }
    return g_nominees[best_index];
}
```

Teste headless para `--selftest`:

```c
bool selftest_publicvote_shutdown_use(void)
{
    publicvote_init();
    publicvote_shutdown();

    const int nominees[2] = {0, 1};
    bool run_after_shutdown = publicvote_run(1234u, nominees, 2, NULL);

    publicvote_clear();
    return !run_after_shutdown &&
           publicvote_count() == 0 &&
           publicvote_percent(0) == -1 &&
           publicvote_eliminated() == -1;
}
```

Observacao: para invalido/duplicado, soma 100, empate e seed nao ha bug concreto adicional no codigo auditado; as validacoes existentes ja cobrem esses casos. Init/shutdown repetido e idempotente.
