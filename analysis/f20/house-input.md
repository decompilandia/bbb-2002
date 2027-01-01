# Auditoria de input na casa

## Evidências

- `house_input_click` (linhas ~96-125): hit-test do menu, clique em participante, clique em objeto e fallback para `autonomy_walk`.
- `house_input_at` (linhas ~24-40): seleção de participante por hitbox circular/retangular e desempate por `p->y`.
- `act` (linhas ~64-81): execução de ação, modo conspiração e fechamento do menu.
- `house_input_render` (linhas ~82-95): desenho do menu e habilitação visual das ações.
- `house_input_close` (linha ~54): reset de `target`, `object`, `actions`, `count` e `conspiracy`.

## Gaps ordenados por impacto jogável

1. **Alto — clique em gap/margem do menu pode executar ação errada.**  
   Em `house_input_click`, `row=(y-76)/21` é calculado sem validar que o clique está dentro da área pintada da linha (`396..623`, altura 19 px). Cliques nos 2 px de espaçamento entre linhas ou abaixo da última linha podem mapear para uma linha anterior/incorreta. Evidência: linhas ~98-101.

2. **Alto — clique na margem lateral do menu pode disparar ação.**  
   O teste externo usa `x>=388 && x<632`, mas as linhas são desenhadas em `x=396`, largura `228`. Assim, cliques nas margens laterais dentro da faixa vertical de uma linha podem chamar `act(row)`. Evidência: linhas ~84, ~91, ~98-101.

3. **Médio — `act` não revalida alvo/objeto antes de executar.**  
   Após abrir o menu, o alvo ou objeto pode ter se tornado inválido; `act` chama `autonomy_interact`/`autonomy_object` sem verificar estado atual. Evidência: linhas ~75-79.

4. **Médio — `g_selected` pode ficar obsoleto após fechamento.**  
   `house_input_close` não limpa `g_selected`; o ponteiro pode continuar referenciando participante eliminado/inativo. Evidência: linhas ~54 e ~109.

5. **Médio (inferência) — `house_input_at` filtra apenas eliminados.**  
   Participantes inativos, mas não eliminados, continuam clicáveis. Evidência: linha ~33.

6. **Médio/Baixo — câmera sem feedback de falha de unproject.**  
   Se `house_view_unproject` falhar, o clique simplesmente não faz nada, sem feedback ao jogador. Controles de arrasto/zoom não aparecem neste módulo. Evidência: linhas ~122-124.

7. **Baixo (inferência) — dropdowns não são tratados neste arquivo.**  
   O menu atual é uma lista popup fixa; não há camada genérica de dropdown, z-order ou múltiplos popups. Evidência: ausência de estruturas de dropdown em `house_input.c`.

## Patch mínimo pronto para aplicar

```diff
--- a/src/house_input.c
+++ b/src/house_input.c
@@ -96,10 +96,16 @@ void house_input_click(int x, int y) {
     if(simulation_screen()!=SIM_HOUSE || simulation_watching())return;
     if(count && x>=388 && x<632 && y>=43 && y<77+count*21) {
         if(y>=76) {
             int row=(y-76)/21;
-            if(conspiracy || target<0 || (row<count && autonomy_action_available(simulation_player(),target,actions[row])))act(row);
+            int row_top=76+row*21;
+            bool on_row = row>=0 && row<count &&
+                          x>=396 && x<624 &&
+                          y>=row_top && y<row_top+19;
+            bool allowed = conspiracy || target<0 ||
+                           (on_row && autonomy_action_available(simulation_player(),target,actions[row]));
+            if(on_row && allowed) act(row);
         } else house_input_close();
         return;
     }
```

## Teste headless proposto

Criar um harness headless com stubs para `simulation_*`, `game_*`, `autonomy_*`, `house_view_*` e `house_objects`, registrando a última ação executada.

```c
static int g_last_action = -1;

void autonomy_interact(int player, int target, int action, int extra) {
    (void)player; (void)target; (void)extra;
    g_last_action = action;
}

void autonomy_object(int player, int action, int x, int y) {
    (void)player; (void)x; (void)y;
    g_last_action = action;
}

void test_house_input_menu_row_bounds(void) {
    /* Setup: SIM_HOUSE, jogador válido, um participante clicável e menu aberto. */
    house_input_init();
    house_input_click(participant_screen_x, participant_screen_y);
    assert(house_input_menu_open());

    int n = house_input_action_count();
    for (int i = 0; i < n; ++i) {
        /* Reabre o menu após cada ação, pois act() fecha o menu. */
        house_input_click(participant_screen_x, participant_screen_y);
        g_last_action = -1;

        /* Clique válido dentro da linha deve executar a ação correspondente. */
        house_input_click(400, 76 + i * 21 + 5);
        assert(g_last_action == house_input_action_id(i));
    }

    for (int i = 0; i < n; ++i) {
        house_input_click(participant_screen_x, participant_screen_y);
        g_last_action = -1;

        /* Clique no gap de 2 px não deve executar ação. */
        house_input_click(400, 76 + i * 21 + 20);
        assert(g_last_action == -1);
        assert(house_input_menu_open());
    }

    for (int i = 0; i < n; ++i) {
        house_input_click(participant_screen_x, participant_screen_y);
        g_last_action = -1;

        /* Clique na margem lateral não deve executar ação. */
        house_input_click(390, 76 + i * 21 + 5);
        assert(g_last_action == -1);
        assert(house_input_menu_open());
    }

    house_input_click(participant_screen_x, participant_screen_y);
    g_last_action = -1;

    /* Clique abaixo da última linha não deve executar ação. */
    house_input_click(400, 77 + house_input_action_count() * 21);
    assert(g_last_action == -1);
}
```

Critérios de aceite: nenhuma ação executada em gaps/margens/área abaixo do menu; toda ação válida corresponde exatamente à linha clicada; menu permanece aberto em cliques inválidos.