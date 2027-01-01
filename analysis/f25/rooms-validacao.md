# frente 25 - rooms-validacao (beam)

TAREFA: auditar rooms: id de comodo invalido, participante fora dos slots, ocupacao inconsistente.

---

Nenhum bug concreto identificado no código fornecido: `rooms_get`/`rooms_name`/`rooms_contains` já validam `RoomId`, `rooms_at_point` itera apenas `ROOM_COUNT` entradas e retorna `ROOM_NONE` fora das áreas, e não há aritmética com entrada de usuário que cause overflow/NaN.

| Bug | Cenario | Correcao minima em C |
|---|---|---|
| (nenhum) | validacoes existentes cobrem id invalido, NULL e indice fora do buffer | nenhuma alteracao necessaria |

Teste headless (sanidade, para `--selftest`):

```c
int rooms_selftest(void) {
    if (rooms_count() != ROOM_COUNT) return 1;
    if (rooms_get((RoomId)-2) != NULL) return 1;
    if (rooms_get((RoomId)ROOM_COUNT) != NULL) return 1;
    if (rooms_name(ROOM_NONE) != NULL) return 1;
    if (rooms_at_point(-10000, -10000) != ROOM_NONE) return 1;
    if (rooms_contains((RoomId)ROOM_COUNT, 0, 0)) return 1;

    const RoomInfo *q = rooms_get(ROOM_QUARTO);
    if (!q || q->capacity < 1) return 1;
    if (!rooms_contains(ROOM_QUARTO, q->x, q->y)) return 1;
    return 0;
}
```
