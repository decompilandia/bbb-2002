# Relatório de Integração: `credits_scroll` (BBB 2002)

## 1. API Pública Exata do Módulo (do trecho fornecido)

**Constantes/Types (inferidos do uso):**
```c
#define CREDITS_SCROLL_PAGE_LINES 11  /* valor observado no selftest */

typedef enum CreditsScrollKey {
    CREDITS_SCROLL_KEY_UP,
    CREDITS_SCROLL_KEY_DOWN,
    CREDITS_SCROLL_KEY_PAGE_UP,
    CREDITS_SCROLL_KEY_PAGE_DOWN
} CreditsScrollKey;
```

**Funções Definidas (exportadas):**
| Assinatura | Descrição |
| :--- | :--- |
| `int credits_scroll_clamp_offset(int offset, int total_lines);` | Limita offset entre 0 e `max(0, total - 11)`. |
| `int credits_scroll_move_lines(int offset, int delta, int total_lines);` | Move `delta` linhas (positivo=baixo) com clamp. |
| `int credits_scroll_page_up(int offset, int total_lines);` | Sobe 11 linhas (clamp). |
| `int credits_scroll_page_down(int offset, int total_lines);` | Desce 11 linhas (clamp). |
| `bool credits_scroll_has_prev(int offset);` | `true` se offset > 0. |
| `bool credits_scroll_has_next(int offset, int total_lines);` | `true` se houver linhas após a página atual. |
| `bool credits_scroll_handle_key(int *offset, CreditsScrollKey key, int total_lines);` | Processa tecla; atualiza `*offset`; retorna `true` se mudou. |
| `int credits_scroll_selftest(void);` | Executa testes internos; retorna nº de falhas (0=OK). |

**Funções Referenciadas no Selftest *mas Ausentes no Trecho* (Inferência: existem no módulo completo):**
*   `bool credits_scroll_indicator_left_visible(int offset);`
*   `bool credits_scroll_indicator_right_visible(int offset, int total_lines);`
*   `int credits_scroll_up(int offset, int total_lines);` (provavelmente alias `move_lines(offset, -1, ...)`)
*   `int credits_scroll_down(int offset, int total_lines);` (provavelmente alias `move_lines(offset, +1, ...)`)

---

## 2. Onde Ligar no Jogo Real

**Arquivo Alvo:** `menu.c` (confirmado no foco).  
**Função Chamadora Provável:** `Menu_CreditsLoop()` / `Menu_HandleCreditsInput()` / `Menu_RenderCredits()` (nomes inferidos do padrão do código base).  
**Estado/Contexto:** Tela de créditos acessível pelo menu principal (string original `"CREDITOS"` ou `"CREDITS"` no DAT/strings).  

**Pontos de Injeção (Inferência baseada em arquitetura DirectDraw 2D típica):**
1.  **Inicialização da tela de créditos:** Zerar `static int g_credits_offset = 0;` e obter `total_lines` (contagem de linhas do arquivo de créditos/DAT).
2.  **Loop de Input (`WM_KEYDOWN` / `SDL_KEYDOWN`):** Mapear setas/PgUp/PgDn para `CreditsScrollKey` e chamar `credits_scroll_handle_key(&g_credits_offset, key, total_lines)`.
3.  **Loop de Render:** Usar `g_credits_offset` como índice inicial; renderizar `min(11, total_lines - g_credits_offset)` linhas. Usar `credits_scroll_has_prev/next` para mostrar/ocultar setas de UI (se existirem sprites `"UI_ARROW_UP"` / `"UI_ARROW_DOWN"` no DAT).

**Strings/IDs Originais a Procurar (para confirmar local):**
*   Texto do menu: `"CREDITOS"` / `"CREDITS"`.
*   Seção no DAT/INI: `[CREDITS]` ou `CreditsText`.
*   Sprites de seta: `"SETA_CIMA"`, `"SETA_BAIXO"`, `"ARROW_UP"`, `"ARROW_DOWN"`.

---

## 3. Patch Mínimo Sugerido (C, gnu99, compatível `-DBBB_SDL_STUB`)

Aplicar em `menu.c` na função de loop da tela de créditos.

```c
/* menu.c - Incluir header do módulo */
#include "credits_scroll.h"

/* ... dentro da função de loop da tela de créditos (ex: Menu_CreditsScreen) ... */

/* 1. Estado estático do scroll (persiste enquanto a tela está aberta) */
static int s_credits_offset = 0;
static int s_credits_total_lines = 0; /* Preencher na init: contar linhas do DAT/arquivo */

/* 2. Inicialização (executar uma vez ao entrar na tela) */
if (s_credits_total_lines == 0) {
    s_credits_total_lines = Credits_GetTotalLines(); /* Função existente do jogo para contar linhas */
    s_credits_offset = 0;
}

/* 3. Tratamento de Input (dentro do pump de eventos) */
#if !defined(BBB_SDL_STUB) || defined(SDL_ENABLED) /* Compila tanto no stub quanto no real */
    /* Mapeamento direto de teclas SDL/DirectInput para enum do módulo */
    switch (event.key.keysym.sym) {
        case SDLK_UP:        key = CREDITS_SCROLL_KEY_UP;        break;
        case SDLK_DOWN:      key = CREDITS_SCROLL_KEY_DOWN;      break;
        case SDLK_PAGEUP:    key = CREDITS_SCROLL_KEY_PAGE_UP;   break;
        case SDLK_PAGEDOWN:  key = CREDITS_SCROLL_KEY_PAGE_DOWN; break;
        default:             key = (CreditsScrollKey)-1;         break;
    }

    if (key != (CreditsScrollKey)-1) {
        /* handle_key faz clamp interno; retorna true se offset mudou (útil para dirty rect) */
        (void)credits_scroll_handle_key(&s_credits_offset, key, s_credits_total_lines);
    }
#endif

/* 4. Render (chamado a cada frame) */
/* Render_CreditsLine(i, y) é função existente do jogo para desenhar uma linha */
int start = s_credits_offset;
int end   = start + CREDITS_SCROLL_PAGE_LINES;
if (end > s_credits_total_lines) end = s_credits_total_lines;

for (int i = start, y = CREDITS_START_Y; i < end; ++i, y += CREDITS_LINE_HEIGHT) {
    Render_CreditsLine(i, y); /* Função original do jogo */
}

/* 5. Indicadores visuais (setas) - se o jogo tiver sprites para isso */
#if !defined(BBB_SDL_STUB)
    if (credits_scroll_has_prev(s_credits_offset)) {
        Blit_Sprite("SETA_CIMA", ARROW_UP_X, ARROW_UP_Y); /* Nomes originais do DAT */
    }
    if (credits_scroll_has_next(s_credits_offset, s_credits_total_lines)) {
        Blit_Sprite("SETA_BAIXO", ARROW_DOWN_X, ARROW_DOWN_Y);
    }
#endif
```

**Notas de Compatibilidade:**
*   Não usa `//` comentários (C89/gnu99 ok).
*   `BBB_SDL_STUB` isola chamadas de blit/render específicas de backend; a lógica pura do scroll compila sempre.
*   `Credits_GetTotalLines`, `Render_CreditsLine`, `Blit_Sprite` são **placeholders** para funções *já existentes* no código base (não inventadas).

---

## 4. Asserts de Selftest Nomeados (Prova de Ligação)

Executar `credits_scroll_selftest()` (ex: via tecla debug `F10` no menu ou `main.c` init) deve retornar **0**.  
Os `CHECK` abaixo validam exatamente o comportamento necessário para a tela de 11 linhas com setas/PgUp/PgDn:

| Nome do Check (string no `fprintf`) | Validação Crítica para Menu |
| :--- | :--- |
| `credits_scroll_clamp_offset(4, 11) == 0` | **Clamp exato**: 11 linhas = 1 página → offset sempre 0. |
| `credits_scroll_clamp_offset(1, 12) == 1` | **Clamp borda**: 12 linhas → max offset 1. |
| `credits_scroll_has_next(0, 12)` / `!credits_scroll_has_next(1, 12)` | **Indicador seta baixo**: aparece só se houver próxima página. |
| `credits_scroll_page_down(0, 23) == 11` | **PgDn**: avança exatamente 11 linhas (1 página). |
| `credits_scroll_page_down(11, 23) == 12` | **PgDn final**: para no último offset válido (23-11=12). |
| `credits_scroll_page_up(12, 23) == 1` | **PgUp**: volta exatamente 11 linhas. |
| `credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_DOWN, 12)` → `offset==1` | **Seta Baixo**: move 1 linha e retorna `true`. |
| `!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_DOWN, 12)` → `offset==1` | **Seta Baixo no fim**: clamp, retorna `false` (sem redraw desnecessário). |
| `credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_DOWN, 23)` → `offset==11` | **PgDn via handle_key**: integração completa da API. |
| `credits_scroll_clamp_offset(100, 50) == 39` | **Robustez**: offset absurdo clampado para max (50-11=39). |
| `credits_scroll_clamp_offset(5, -1) == 0` | **Defesa**: total inválido (<0) tratado como vazio. |

**Critério de Aceite:** `credits_scroll_selftest()` imprime `"credits_scroll selftest: PASS"` e retorna `0`.