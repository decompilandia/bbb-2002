# frente 28 - angel-validacao2 (beam)

TAREFA: auditar angel (2a passagem): imunidade repetida, id invalido, dia invalido.

---

| Bug | Cenário | Correção mínima em C |
|---|---|---|
| Concessão repetida de imunidade ainda ativa | `angel_grant(0, 1)` seguido de `angel_grant(1, 2)` sobrescreve o holder e reseta `s_used=false`, permitindo reutilizar imunidade não usada | Em `angel_grant`, rejeitar se já houver imunidade ativa: `if (s_holder != -1 && !s_used) return false;` |
| ID inválido | Validação existente (`< 0` ou `>= GAME_MAX_PARTICIPANTS`) já cobre; sem bug concreto adicional | Nenhuma alteração |
| Dia inválido | Validação existente (`day < 0`) já cobre; sem bug concreto adicional | Nenhuma alteração |

```c
bool angel_grant(int participant_id, int day)
{
    if (!s_initialized || participant_id < 0 ||
        participant_id >= GAME_MAX_PARTICIPANTS || day < 0) {
        return false;
    }
    if (s_holder != -1 && !s_used) {
        return false;
    }
    s_holder = participant_id;
    s_day = day;
    s_used = false;
    return true;
}
```

```c
static int test_angel_repeated_immunity_headless(void)
{
    angel_init();
    angel_clear();

    if (!angel_grant(0, 1)) return 0;
    if (angel_grant(1, 2)) return 0;          /* imunidade ativa: deve falhar */
    if (!angel_use_immunity(0)) return 0;
    if (!angel_grant(1, 2)) return 0;         /* após uso: pode conceder */
    if (angel_grant(-1, 1)) return 0;        /* id inválido */
    if (angel_grant(12, 1)) return 0;        /* id inválido */
    if (angel_grant(0, -1)) return 0;        /* dia inválido */

    angel_shutdown();
    return 1;
}
```
