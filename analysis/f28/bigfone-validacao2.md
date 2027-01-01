# frente 28 - bigfone-validacao2 (beam)

TAREFA: auditar bigfone (2a passagem): atender sem tocar, id invalido, hora invalida, repeticao.

---

| Bug | Cenário | Correção mínima em C |
|---|---|---|
| Nenhum bug concreto nos cenários auditados | atender sem tocar, id inválido, hora inválida, repetição | Sem patch: guards existentes já cobrem (`!g_ringing`, bounds de `participant_id`, `hour 0..23`, bloqueio de re-ring) |

```c
int bigfone_selftest(void)
{
    bigfone_init();

    /* atender sem tocar: não altera estado */
    if (bigfone_answer(0) != -1) return 1;
    if (bigfone_last_answerer() != -1) return 1;

    /* id inválido não atende e não derruba o toque */
    if (!bigfone_ring(1, 12, 0)) return 1;
    if (bigfone_answer(12) != -1) return 1;
    if (bigfone_answer(-1) != -1) return 1;
    if (!bigfone_is_ringing()) return 1;

    /* hora inválida */
    bigfone_clear();
    if (bigfone_ring(1, 24, 0)) return 1;
    if (bigfone_ring(1, -1, 0)) return 1;

    /* repetição de toque bloqueada */
    if (!bigfone_ring(1, 12, 0)) return 1;
    if (bigfone_ring(2, 13, 0)) return 1;
    if (bigfone_answer(0) != 0) return 1;

    bigfone_shutdown();
    return 0;
}
```
