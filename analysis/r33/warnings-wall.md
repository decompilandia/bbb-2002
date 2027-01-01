# Diagnóstico e Patches para 7 Warnings -Wall -Wextra

## Resumo dos Problemas

| Arquivo:Linha | Warning | Variável/Função | Contexto | Ação |
|---|---|---|---|---|
| scene.c:45 | static nunca definida | `get_participant_pos` | Forward declaration sem implementação, não usada | **Remover** forward declaration |
| paredao_screen.c:82 | função não usada | `draw_text` | Static function definida mas não chamada | **Remover** ou `(void)` se API pública |
| menu.c:289 | variável não usada | `color` | Provavelmente sobra de refatoração | **Remover** declaração |
| main.c:789 | variável não usada | `i` | Loop index não utilizado | **Remover** ou `(void)i` |
| iso.c:140 | função não usada | `screen_to_iso` | Implementada mas nunca chamada | **Remover** (static, não exportada) |
| hud.c:125/127 | variáveis não usadas | `fb`, `fh` | `fh` não usada em `draw_filled_rect`; `fb`/`fh` em `draw_rect_border` | **Remover** `fh`; `(void)fb; (void)fh` em `draw_rect_border` |

---

## Patches Prontos para Aplicar

### 1. scene.c:45 - Remover forward declaration órfã

```diff
--- src/scene.c
+++ src/scene.c
@@ -42,7 +42,6 @@ static const uint8_t participant_colors[12][3] = {
 
 /* Forward declarations */
 static bool write_ppm(const char *path, uint8_t *pixels, int w, int h);
 static void draw_rect(uint8_t *pixels, int img_w, int img_h,
                      int x, int y, int w, int h, const uint8_t color[3]);
 static void draw_grid(uint8_t *pixels, int img_w, int img_h);
-static void get_participant_pos(int slot, int tick, int *x, int *y);
 
 /*
  * Run season simulation header
```

**Justificativa:** A função é declarada mas nunca implementada nem chamada. O código usa `game_get_participant()` + acesso direto a `p->x, p->y`. Remover elimina o warning sem impacto funcional.

---

### 2. iso.c:140 - Remover `screen_to_iso` não usada

```diff
--- src/iso.c
+++ src/iso.c
@@ -137,13 +137,6 @@ void iso_to_screen(int ix, int iy, int *sx, int *sy)
 }
 
-void screen_to_iso(int sx, int sy, int *ix, int *iy)
-{
-    /* Convert screen coordinates to isometric tile coordinates */
-    float half_w = ISO_TILE_WIDTH / 2.0f;
-    float half_h = ISO_TILE_HEIGHT / 2.0f;
-    
-    *ix = (int)floor((sx / half_w + sy / half_h) / 2.0f);
-    *iy = (int)floor((sy / half_h - sx / half_w) / 2.0f);
-}
-
 void draw_tile(uint8_t *pixels, int img_w, int img_h,
                int tile_x, int tile_y, IsoTileType type)
 {
@@ -156,7 +149,6 @@ void draw_tile(uint8_t *pixels, int img_w, int img_h,
 
 /* Forward declarations */
 static bool load_house_sprite(void);
 static void free_house_sprite(void);
-static void screen_to_iso(int sx, int sy, int *ix, int *iy);
 static void iso_to_screen(int ix, int iy, int *sx, int *sy);
 static void draw_tile(uint8_t *pixels, int img_w, int img_h,
                       int tile_x, int tile_y, IsoTileType type);
```

**Justificativa:** Função `static` (linkagem interna) implementada mas nunca chamada no arquivo. `iso_to_screen` é usada em `draw_tile` e `draw_sprite`; a inversa não é necessária no fluxo atual (renderização unidirecional tile→screen). Remover ambas definição e forward declaration.

---

### 3. hud.c:125/127 - Corrigir variáveis não usadas em `draw_filled_rect` e `draw_rect_border`

```diff
--- src/hud.c
+++ src/hud.c
@@ -122,8 +122,7 @@ static void draw_text_shadowed(const char *text, int x, int y, uint16_t color)
 static void draw_filled_rect(int x, int y, int w, int h, uint16_t color)
 {
     uint16_t *fb = window_get_framebuffer();
     int fw = window_get_width();
-    int fh = window_get_height();
     
     if (x < 0) { w += x; x = 0; }
     if (y < 0) { h += y; y = 0; }
@@ -138,7 +137,7 @@ static void draw_filled_rect(int x, int y, int w, int h, uint16_t color)
 static void draw_rect_border(int x, int y, int w, int h, uint16_t color)
 {
     uint16_t *fb = window_get_framebuffer();
-    int fw = window_get_width();
-    int fh = window_get_height();
+    (void)fb; (void)fw; (void)fh;
     
     draw_filled_rect(x, y, w, 1, color);
     draw_filled_rect(x, y + h - 1, w, 1, color);
```

**Justificativa:** 
- `draw_filled_rect`: `fh` lido mas nunca usado (clamping vertical usa `fh` implicitamente via `draw_filled_rect` recursivo? Não — o clamping é feito nas chamadas internas). Remover `fh`.
- `draw_rect_border`: `fb`, `fw`, `fh` declarados mas não usados (a função delega para `draw_filled_rect` que já obtém o framebuffer). Marcar como `(void)` para silenciar warning mantendo simetria de API (futuro uso direto).

> **Nota:** `fw` também não usado em `draw_rect_border`; incluí no `(void)` por completude.

---

### 4. paredao_screen.c:82 - `draw_text` não usada

> **Arquivo não fornecido.** Patch genérico baseado no padrão do projeto (funções `static` internas):

```diff
--- src/paredao_screen.c
+++ src/paredao_screen.c
@@ -79,10 +79,6 @@ static void draw_text_shadowed(const char *text, int x, int y, uint16_t color)
 }
 
-static void draw_text(const char *text, int x, int y, uint16_t color)
-{
-    // ... implementação ...
-}
-
 void paredao_screen_render(void)
 {
     // ...
 }
```

**Ou**, se for API pública (declarada em header), use `(void)`:

```c
void draw_text(const char *text, int x, int y, uint16_t color)
{
    (void)text; (void)x; (void)y; (void)color;
    /* TODO: implementar ou remover se obsoleta */
}
```

**Decisão:** Se `static` → **remover**. Se `extern` → **`(void)` + TODO**.

---

### 5. menu.c:289 - `color` não usada

> **Arquivo não fornecido.** Padrão típico:

```diff
--- src/menu.c
+++ src/menu.c
@@ -286,7 +286,6 @@ void menu_render_option(int index, bool selected)
     int y = MENU_Y_START + index * MENU_ITEM_SPACING;
     uint16_t text_color = selected ? MENU_SELECTED_COLOR : MENU_NORMAL_COLOR;
-    uint16_t color = text_color;  // linha 289: variável redundante
     
     draw_text_shadowed(options[index], MENU_X, y, text_color);
 }
```

**Justificativa:** `color` copia `text_color` e não é usada depois. Remover a linha.

---

### 6. main.c:789 - `i` não usada

> **Arquivo não fornecido.** Cenário comum: loop vazio ou variável de índice sobrando.

```diff
--- src/main.c
+++ src/main.c
@@ -786,7 +786,7 @@ int main(int argc, char *argv[])
         }
     }
 
-    for (int i = 0; i < 3; i++) {
+    for (int i = 0; i < 3; i++) { (void)i;
         /* delay ou init steps sem índice */
         sdl_stub_delay(10);
     }
```

**Ou** se o loop for totalmente desnecessário:

```diff
-    for (int i = 0; i < 3; i++) {
+    for (int _ = 0; _ < 3; _++) {
         sdl_stub_delay(10);
     }
```

**Justificativa:** `_` é convenção C para variável intencionalmente ignorada (evita warning sem cast).

---

## Como Testar Headless (selftest 26/26)

```bash
# 1. Build com flags de warning
gcc -Wall -Wextra -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl

# 2. Verificar zero warnings
# (deve compilar limpo)

# 3. Rodar selftest completo
/tmp/bbb --selftest
# Esperado: 26/26 passed

# 4. Testes funcionais rápidos
/tmp/bbb --scene-test --ticks 50 --output /tmp/scene.ppm
/tmp/bbb --iso-test --output /tmp/iso.ppm
/tmp/bbb --hud-test --frames 10

# 5. Valgrind (opcional, sem leaks)
valgrind --leak-check=full --error-exitcode=1 /tmp/bbb --selftest
```

### Verificações Específicas Pós-Patch

| Teste | Comando | Critério de Sucesso |
|---|---|---|
| Scene simulation | `/tmp/bbb --scene-test --ticks 20` | Gera `scene.ppm` 800x600, 12 sprites visíveis |
| ISO renderer | `/tmp/bbb --iso-test` | Gera `iso.ppm` com tiles diamantados + house sprite |
| HUD render | `/tmp/bbb --hud-test --frames 5` | Framebuffer preenchido sem segfault |
| Paredão | `/tmp/bbb --paredao-test` | Tela renderiza sem crash |
| Menu navigation | `/tmp/bbb --menu-test` | Navegação up/down/enter funcional |

---

## Checklist de Aplicação

- [ ] Aplicar patch **scene.c** (remover forward declaration linha 45)
- [ ] Aplicar patch **iso.c** (remover `screen_to_iso` + forward declaration)
- [ ] Aplicar patch **hud.c** (remover `fh` em `draw_filled_rect`; `(void)` em `draw_rect_border`)
- [ ] Editar **paredao_screen.c**: remover `draw_text` static ou `(void)` params
- [ ] Editar **menu.c**: remover linha `uint16_t color = text_color;`
- [ ] Editar **main.c**: `(void)i` ou renomear para `_` no loop linha 789
- [ ] `make clean && make` (ou comando gcc acima)
- [ ] Confirmar **0 warnings** `-Wall -Wextra`
- [ ] Rodar **selftest 26/26**
- [ ] Validar outputs visuais (PPMs) se alterações afetarem render