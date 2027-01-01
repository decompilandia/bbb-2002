# Auditoria HUD e painel de ações

## Evidências

- `hud_render(int selected)` define `int player = simulation_player();` e só usa `selected` no fallback `if (!(player >= 0 && player < gs->participant_count)) player = selected;`. Os retratos dos outros participantes são desenhados por `portrait_cell`, mas não alteram o participante exibido.
- `hud_toggle_relations(void)` alterna `show_relations`, mas neste arquivo não há região de clique nem despacho de mouse; os cabeçalhos `menu_get_string(309)`, `menu_get_string(310)`, `menu_get_string(349)` e `menu_get_string(350)` são apenas desenhados.
- `speed` é recebido em `hud_set_status`, lido por `hud_get_speed`, mas não é usado em `hud_render`.
- Os textos principais usam `menu_get_string` (`300`, `301..307`, `308`, `309`, `310`, `349`, `350`, `355/357/359/361/363`, `450`, `311/312`), preservando strings originais.
- `fit_text` trunca com `snprintf(dst + len, cap - len, "...")`; se `cap - len < 4`, a reticências pode ser escrita parcialmente.

## Gaps ordenados por impacto jogável

1. **Seleção de participante ignorada (alto)** — retratos funcionam como botões mortos: `selected` não prevalece sobre `simulation_player()`.
2. **Cabeçalhos/botões sem clique visível (alto)** — `309`, `310`, `349`, `350` e `hud_toggle_relations` não têm tratamento de clique neste módulo.
3. **Velocidade não exibida (médio)** — `speed` é estado morto na renderização.
4. **`fit_text` pode gerar reticências parciais (médio/baixo)** — escrita de `"..."` sem garantir espaço suficiente.
5. **Fallback de `hud_need_label` (baixo)** — índice inválido retorna `menu_get_string(350)`, não um rótulo de necessidade.
6. **`live_needs[player]` depende de sincronização externa (baixo)** — sem validação adicional de faixa além da já existente para `player`.

## Patch C mínimo

```diff
--- a/hud.c
+++ b/hud.c
@@ -150,10 +150,12 @@ void hud_render(int selected) {
     GameState *gs = game_get_state();
     if (!initialized || !gs) return;
 
-    int player = simulation_player();
-    if (!(player >= 0 && player < gs->participant_count))
-        player = selected;
+    int player = selected;
+    if (!(player >= 0 && player < gs->participant_count &&
+          game_is_participant_active(player)))
+        player = simulation_player();
     if (player < 0 || player >= gs->participant_count) {
         player = -1;
         for (int i = 0; i < gs->participant_count; i++)
@@ -62,12 +62,16 @@ static void fit_text(char *dst, size_t cap, const char *src, int max_width) {
     while (len > 0) {
         do { len--; } while (len && ((unsigned char)dst[len] & 0xc0) == 0x80);
         dst[len] = '\0';
         if (font_measure_text(dst) + font_measure_text("...") <= max_width) break;
     }
-    snprintf(dst + len, cap - len, "...");
+    if (len + 4 <= cap) {
+        snprintf(dst + len, cap - len, "...");
+    } else if (cap > 0) {
+        dst[cap - 1] = '\0';
+    }
 }
```

## Teste headless proposto

Compilar um executável de fumaça com stubs mínimos de `window`, `font`, `artwork`, `game`, `simulation`, `daycycle`, `menu`, `roster`, `relations`, `status_lines` e `needs`. Inicializar estado com 2 participantes ativos, chamar `hud_set_status(needs, 0, 1)`, depois `hud_render(-1)` e `hud_render(1)`. Validar com ASan/UBSan que não há crash nem escrita fora de buffer. Como `selected` não é exposto publicamente, o teste deve verificar indiretamente que a renderização aceita seleção válida/inválida sem falha; se necessário, adicionar getter de depuração apenas em build de teste.