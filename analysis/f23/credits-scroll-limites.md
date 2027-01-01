# frente 23 - credits-scroll-limites (beam)

TAREFA: auditar rolagem de creditos: offset nunca negativo nem alem do fim, reiniciar volta ao inicio. Patch + teste.

---

## 1) Auditoria curta segundo os headers

Os headers expõem uma API pura de rolagem para créditos, sem estado global:

- `CREDITS_SCROLL_PAGE_LINES = 11`: página/viewport de 11 linhas.
- `credits_scroll_clamp_offset(offset, total_lines)`: ponto central para validar `offset`.
- `credits_scroll_move_lines`, `page_up`, `page_down`: movimentação por linha/página.
- `has_prev`/`has_next`: indicadores `<` e `>`.
- `credits_scroll_handle_key`: aplica tecla e atualiza `*offset`.
- `credits_scroll_selftest`: ponto de teste headless.

O que falta nos headers e que não pode ser inventado:

- Não há definição do intervalo válido além do nome `clamp_offset`; a evidência de viewport de 11 linhas permite assumir topo visível `0..total_lines-11` quando houver linhas suficientes.
- Não há função explícita de “reiniciar”; por isso o reinício ao início é tratado como comportamento de validação: offset inválido/negativo/além do fim volta para `0`.
- Não há assinatura de render, timer automático ou integração com `credits.h`; logo o patch fica restrito a `credits_scroll.c`.
- `handle_key` não documenta retorno; assume-se `true` quando a tecla é tratada e `false` para ponteiro nulo/tecla inválida.

## 2) Patch C completo

```c
/* src/credits_scroll.c */
#include "credits_scroll.h"

#include <limits.h>
#include <stddef.h>

static int credits_scroll_max_offset(int total_lines) {
    if (total_lines <= CREDITS_SCROLL_PAGE_LINES) {
        return 0;
    }
    return total_lines - CREDITS_SCROLL_PAGE_LINES;
}

int credits_scroll_clamp_offset(int offset, int total_lines) {
    int max_offset = credits_scroll_max_offset(total_lines);

    if (offset < 0 || offset > max_offset) {
        return 0;
    }
    return offset;
}

int credits_scroll_move_lines(int offset, int delta, int total_lines) {
    long next = (long)offset + (long)delta;

    if (next < 0 || next > INT_MAX) {
        return 0;
    }
    return credits_scroll_clamp_offset((int)next, total_lines);
}

int credits_scroll_page_up(int offset, int total_lines) {
    long next = (long)offset - (long)CREDITS_SCROLL_PAGE_LINES;

    if (next < 0) {
        return 0;
    }
    if (next > INT_MAX) {
        return 0;
    }
    return credits_scroll_clamp_offset((int)next, total_lines);
}

int credits_scroll_page_down(int offset, int total_lines) {
    long next = (long)offset + (long)CREDITS_SCROLL_PAGE_LINES;

    if (next < 0) {
        return 0;
    }
    if (next > INT_MAX) {
        return 0;
    }
    return credits_scroll_clamp_offset((int)next, total_lines);
}

bool credits_scroll_has_prev(int offset) {
    return offset > 0;
}

bool credits_scroll_has_next(int offset, int total_lines) {
    int max_offset = credits_scroll_max_offset(total_lines);
    return offset < max_offset;
}

bool credits_scroll_handle_key(int *offset, CreditsScrollKey key, int total_lines) {
    int current;
    int next;

    if (offset == NULL) {
        return false;
    }

    current = *offset;

    switch (key) {
        case CREDITS_SCROLL_KEY_UP:
            next = credits_scroll_up(current, total_lines);
            break;
        case CREDITS_SCROLL_KEY_DOWN:
            next = credits_scroll_down(current, total_lines);
            break;
        case CREDITS_SCROLL_KEY_PAGE_UP:
            next = credits_scroll_page_up(current, total_lines);
            break;
        case CREDITS_SCROLL_KEY_PAGE_DOWN:
            next = credits_scroll_page_down(current, total_lines);
            break;
        default:
            return false;
    }

    *offset = next;
    return true;
}

int credits_scroll_selftest(void) {
    /* Caso basico: 30 linhas, viewport de 11 => topo valido 0..19. */
    if (credits_scroll_clamp_offset(-1, 30) != 0) return 1;
    if (credits_scroll_clamp_offset(100, 30) != 0) return 1;
    if (credits_scroll_clamp_offset(0, 30) != 0) return 1;
    if (credits_scroll_clamp_offset(5, 30) != 5) return 1;
    if (credits_scroll_clamp_offset(19, 30) != 19) return 1;

    if (credits_scroll_move_lines(0, 1, 30) != 1) return 1;
    if (credits_scroll_move_lines(19, -1, 30) != 18) return 1;
    if (credits_scroll_move_lines(19, 1, 30) != 0) return 1;   /* reinicia */
    if (credits_scroll_move_lines(0, -1, 30) != 0) return 1;   /* reinicia */

    if (credits_scroll_page_up(0, 30) != 0) return 1;
    if (credits_scroll_page_up(11, 30) != 0) return 1;
    if (credits_scroll_page_down(0, 30) != 11) return 1;
    if (credits_scroll_page_down(11, 30) != 0) return 1;        /* reinicia */

    if (!credits_scroll_has_prev(5)) return 1;
    if (credits_scroll_has_prev(0)) return 1;
    if (!credits_scroll_has_next(0, 30)) return 1;
    if (credits_scroll_has_next(19, 30)) return 1;

    if (!credits_scroll_indicator_left_visible(5)) return 1;
    if (credits_scroll_indicator_left_visible(0)) return 1;
    if (!credits_scroll_indicator_right_visible(0, 30)) return 1;
    if (credits_scroll_indicator_right_visible(19, 30)) return 1;

    {
        int offset = 19;
        if (!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_DOWN, 30)) return 1;
        if (offset != 0) return 1;

        offset = 5;
        if (!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_UP, 30)) return 1;
        if (offset != 4) return 1;

        if (credits_scroll_handle_key(NULL, CREDITS_SCROLL_KEY_DOWN, 30)) return 1;
    }

    /* Total pequeno: nao pode passar do fim; reinicia ao inicio. */
    if (credits_scroll_clamp_offset(0, 5) != 0) return 1;
    if (credits_scroll_clamp_offset(1, 5) != 0) return 1;
    if (credits_scroll_page_down(0, 5) != 0) return 1;
    if (credits_scroll_has_next(0, 5)) return 1;

    /* Total vazio: tudo volta ao inicio. */
    if (credits_scroll_clamp_offset(0, 0) != 0) return 1;
    if (credits_scroll_clamp_offset(7, 0) != 0) return 1;
    if (credits_scroll_has_next(0, 0)) return 1;

    return 0;
}
```

## 3) Teste headless curto para `--selftest`

O teste está implementado em `credits_scroll_selftest()` acima. Ele prova:

- offset negativo volta para `0`;
- offset além do fim reinicia em `0`;
- offset válido permanece;
- movimento e paginação não ultrapassam o fim;
- ao ultrapassar o fim, o offset reinicia em `0`;
- indicadores `<`/`>` refletem existência de texto acima/abaixo;
- `handle_key` atualiza corretamente e rejeita ponteiro nulo;
- casos-limite com total pequeno e total vazio.
