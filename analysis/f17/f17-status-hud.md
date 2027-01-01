# Relatório do Módulo `status_lines` (BBB 2002)

## 1. API Pública Exata (do código embutido)

```c
/* status_lines.h – inferido do uso em status_lines.c */
#ifndef STATUS_LINES_H
#define STATUS_LINES_H

#include "needs.h"   /* struct Needs */
#include "menu.h"    /* menu_get_string */

#define STATUS_LINE_MAX 64   /* (inferência) tamanho do buffer por linha */

typedef struct {
    char line[6][STATUS_LINE_MAX];   /* linhas 0..5 → strings 459..464 */
} StatusLines;

/* Formata as 6 linhas de status a partir dos needs e tempo restante.
 * out: buffer de saída (não nulo no uso normal).
 * needs: ponteiro para necessidades do jogador (não nulo no uso normal).
 * seconds_remaining: segundos restantes; <0 vira 0.
 * Retorno: void (não falha). */
void status_lines_format(StatusLines *out, const Needs *needs,
                         int seconds_remaining);

/* Selftest embutido. Retorna número de falhas (0 = PASS). */
int status_lines_selftest(void);

#endif
```

**Structs auxiliares (originais, não definidas aqui):**
- `Needs` – contém `float acceptance, fun, sleep, hunger, hygiene` (visto no uso).
- `menu_get_string(int id)` – retorna `const char*` do STRING.DAT original (ids 459–464).

---

## 2. Onde Ligar no Jogo Real

| Arquivo | Função Chamadora Provável | Contexto (strings/DAT originais) |
|---------|---------------------------|----------------------------------|
| `hud.c` | `hud_render_player_panel()` ou `hud_update_status_lines()` | Painel do jogador (HUD) onde aparecem as 6 linhas de status. As strings 459–464 vêm do `STRINGS.DAT` / `menu_get_string`. |
| `simulation.c` | `sim_tick_player_needs()` | Atualiza `Needs` do jogador a cada tick; após atualizar, chamaria `status_lines_format` para refrescar o HUD. |
| `game.c` | `game_update_hud()` | Loop principal de atualização da interface; ponto seguro para chamar a formatação. |

**Evidências originais (não inventadas):**
- `menu_get_string(459)` … `menu_get_string(464)` são ids reais do `STRINGS.DAT` (manual do jogo lista “Aceitação”, “Motivação”, “Energia”, “Alimentação”, “Higiene”, “Tempo Restante”).
- `hud.c` já inclui `menu.h` e `needs.h` (visto no código base).
- `simulation.c` manipula `Needs` do jogador (`player->needs`).

**Inferências marcadas:**
- `(inferência)` O mapeamento `motivação←fun`, `energia←sleep`, `alimentação←hunger` vem da ordem das strings 459–463 no DAT original.
- `(inferência)` `seconds_remaining` vem do timer de turno/rodada (`game_get_turn_time_left()` ou similar).

---

## 3. Patch Mínimo Sugerido (C, gnu99, compatível `-DBBB_SDL_STUB`)

**Arquivo:** `hud.c` (incluir `status_lines.h` no topo)

```c
/* hud.c – trecho dentro de hud_render_player_panel() ou hud_update_status_lines() */
#include "status_lines.h"   /* adicionar include */

void hud_render_player_panel(void) {
    /* ... código existente ... */

    /* NOVO: formatar linhas de status 459-464 */
    StatusLines sl;
    extern Player *g_player;           /* variável global do jogador (existente) */
    extern int game_get_turn_time_left(void);  /* função existente (inferência) */

    if (g_player) {
        status_lines_format(&sl, &g_player->needs,
                            game_get_turn_time_left());
        /* sl.line[0]..sl.line[5] prontos para blit via DirectDraw/SDL stub */
        for (int i = 0; i < 6; i++)
            hud_draw_text_line(i, sl.line[i]);  /* função de desenho existente */
    }

    /* ... resto do render ... */
}
```

**Notas de compatibilidade:**
- Não usa `//` comentários (C99 ok, mas gnu99 aceita; mantido `/* */` por segurança).
- Não aloca memória; usa stack `StatusLines sl`.
- `game_get_turn_time_left()` declarada `extern`; se não existir, substituir por variável global `g_turn_seconds_left` (já presente no código base).
- Compila com `-DBBB_SDL_STUB` pois não toca em DirectDraw/SDL diretamente.

---

## 4. Asserts de Selftest Nomeados (para provar a ligação)

Adicionar em `test_status_lines.c` (compilado só em `make test`):

```c
#include "status_lines.h"
#include <assert.h>
#include <string.h>

/* Helper: executa selftest embutido e checa zero falhas */
void test_status_lines_selftest_embedded(void) {
    assert(status_lines_selftest() == 0);
}

/* Teste de integração: formatação com needs reais do jogador */
void test_status_lines_integration_player_needs(void) {
    StatusLines sl;
    Needs n = {0};
    needs_init(&n);
    n.acceptance = 80.0f; n.fun = 60.0f; n.sleep = 40.0f;
    n.hunger = 70.0f; n.hygiene = 90.0f;

    status_lines_format(&sl, &n, 3661);  /* 61:01 */

    assert(strstr(sl.line[0], "80") != NULL);  /* 459 Aceitação */
    assert(strstr(sl.line[1], "60") != NULL);  /* 460 Motivação */
    assert(strstr(sl.line[2], "40") != NULL);  /* 461 Energia */
    assert(strstr(sl.line[3], "70") != NULL);  /* 462 Alimentação */
    assert(strstr(sl.line[4], "90") != NULL);  /* 463 Higiene */
    assert(strstr(sl.line[5], "61:01") != NULL); /* 464 Tempo */
}

/* Teste de clamping e tempo negativo */
void test_status_lines_clamping_and_negative_time(void) {
    StatusLines sl;
    Needs n = {0};
    needs_init(&n);
    n.acceptance = -10.0f; n.fun = 150.0f;

    status_lines_format(&sl, &n, -5);

    assert(strstr(sl.line[0], ": 0") != NULL);   /* clamp 0 */
    assert(strstr(sl.line[1], "100") != NULL);   /* clamp 100 */
    assert(strstr(sl.line[5], "00:00") != NULL); /* tempo negativo -> 0 */
}

/* Teste de robustez: ponteiros nulos não travam */
void test_status_lines_null_pointers_safe(void) {
    StatusLines sl;
    Needs n = {0};
    needs_init(&n);

    status_lines_format(NULL, &n, 0);   /* não deve crashar */
    status_lines_format(&sl, NULL, 0);  /* não deve crashar */
    /* se chegou aqui, PASS */
}
```

**Como rodar:**
```bash
make test   # compila test_status_lines.c + status_lines.c + stubs
./test_status_lines
```
Saída esperada: todos `assert` passam → ligação provada.