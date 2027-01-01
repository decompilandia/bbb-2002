# Auditoria de `src/profile.c` (BBB 2002)

## (A) Correções seguras implementáveis já

1. **`profile_render` — game inválido mascarado por fallback**  
   - **Linha aprox.:** 82  
   - **Cenário que quebra:** `game = -1` ou `game = PROFILE_GAME_COUNT` não acessa fora do array por causa do `if`, mas renderiza silenciosamente o jogo 0, escondendo estado inválido.  
   - **Correção mínima:**  
     ```c
     if (game < 0 || game >= PROFILE_GAME_COUNT) return;
     ```

2. **`profile_render` — `chosen`/`secret` não validados quando `stage` ativo**  
   - **Linha aprox.:** 83, 92–95  
   - **Cenário que quebra:** com `stage != 0` e `chosen = 12`, `menu_get_string(90 + chosen)` usa id 102, `chosen % 4`/`chosen / 4` geram coordenadas fora do esperado, `profile_item_id(game, 12)` retorna 0 e `artwork_region(18, 0, 99, ...)` pode ler fora da imagem. `secret` fora de 0..11 torna o ramo `found_tile` inalcançável e mantém estado inválido.  
   - **Correção mínima:** validar apenas quando `stage` estiver ativo, preservando chamadas de estágio 0 que possam usar valores temporários:  
     ```c
     if (stage && (chosen < 0 || chosen >= 12 || secret < 0 || secret >= 12)) return;
     ```

3. **`center` — texto `NULL`**  
   - **Linha aprox.:** 78  
   - **Cenário que quebra:** `menu_get_string` pode retornar `NULL` para id inválido; `font_measure_text(NULL)` pode falhar.  
   - **Correção mínima:**  
     ```c
     if (!text) return;
     ```

4. **`tile_for` — índice de jogo não validado antes de dereferenciar `games[g]`**  
   - **Linha aprox.:** 59  
   - **Cenário que quebra:** chamada direta com `g` inválido causa acesso fora de `games`. Hoje `profile_render` normaliza, mas a função não é autônoma.  
   - **Correção mínima:**  
     ```c
     if (g < 0 || g >= PROFILE_GAME_COUNT) return 0;
     ```

5. **`draw_tile` — tile negativo**  
   - **Linha aprox.:** 73  
   - **Cenário que quebra:** `tile < 0` produz `sx < 0` e leitura inválida em `artwork_region`.  
   - **Correção mínima:**  
     ```c
     if (tile < 0) return;
     ```

6. **Data/hora:** não há manipulação de data ou hora em `src/profile.c`; não há item a corrigir nessa categoria.

## (B) Hipóteses sem evidência

1. **`profile_game_for` / `profile_secret_for` — faixa e overflow de `player`**  
   - **Linha aprox.:** 37, 40  
   - **Cenário:** `player` negativo é convertido para `unsigned`, alterando o resultado do módulo; `player` muito grande pode fazer `(unsigned)player * 5u` envolver. Sem evidência do intervalo válido de jogadores, não é possível fixar uma faixa segura além de `player < 0`.  
   - **Hipótese:** se `player` for sempre não negativo, adicionar `if (player < 0) return -1;` e validar a faixa máxima conhecida do chamador.

2. **`profile_prompt_id` — sentinela 80 para jogo inválido**  
   - **Linha aprox.:** 43  
   - **Cenário:** retorna 80, fora do intervalo documentado 81..88. Pode ser sentinela intencional ou erro.  
   - **Hipótese:** talvez deveria retornar 0 ou -1, mas não há evidência do contrato de `menu_get_string`.

3. **`profile_item_id` — sentinela 0 para entrada inválida**  
   - **Linha aprox.:** 46  
   - **Cenário:** retorna 0, também fora de 102..197.  
   - **Hipótese:** sentinela não documentado; pode ser intencional.

4. **`draw_tile` — limites superiores de `tile`**  
   - **Linha aprox.:** 73  
   - **Cenário:** `tile_for` produz valores válidos para entradas válidas, mas não há validação contra o número real de tiles de cada imagem.  
   - **Hipótese:** se `artwork_region` não fizer clipping, tiles fora da grade podem ler memória inválida; faltam dimensões por imagem no arquivo para provar.

5. **`profile_render` — fallback original para `game` inválido**  
   - **Linha aprox.:** 82  
   - **Cenário:** a correção da seção (A) assume que rejeitar é aceitável. Se o original realmente usava fallback para jogo inválido, isso altera comportamento apenas para entrada impossível.  
   - **Hipótese:** confirmar no binário original se havia fallback ou retorno.

6. **`profile_render` — `stage` como booleano**  
   - **Linha aprox.:** 83, 87, 92  
   - **Cenário:** qualquer valor não zero é tratado como ativo.  
   - **Hipótese:** o original pode exigir estritamente 0 ou 1; sem evidência, não rejeitar outros valores não zero.