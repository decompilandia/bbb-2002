# Relatório — Frente 7: caminhada, paredes e portas (DirectDraw 2D)

## 1. Estado atual do que já existe

O módulo atual está concentrado em `src/walk.c` e já implementa movimento 2D por participante:

- Estado por participante em `WalkState`: `participant_id`, `initialized`, `has_target`, posição atual `x,y` e alvo `tx,ty`.
- Array estático `ws[GAME_MAX_PARTICIPANTS]`, com `last_count` para detectar mudança de quantidade de participantes.
- `walk_reset()` zera todo o estado.
- `walk_is_moving(idx)` informa se há alvo ativo.
- `resolve_index(g, idx)` aceita tanto índice de slot quanto `participant_id`.
- `walk_order(idx, x, y)` valida participante, inicializa posição a partir de `g->participants[i].x/y`, clampa o alvo para `[0, WALK_MAX_X] x [0, WALK_MAX_Y]`, marca `has_target = true` e muda estado para `PARTICIPANT_STATE_WALKING`.
- `walk_update(dt)` sincroniza slots, move cada participante com `WALK_SPEED = 65.0f`, usa `WALK_ARRIVE = 1.0f`, aplica desvio local com ângulos `{0, ±0.6, ±1.2, ±1.8}`, trata chegada, separação mínima `WALK_SEP = 9.0f`, prioriza o jogador humano em colisão entre participantes e sincroniza de volta em `g->participants[i].x/y`.
- `walk_blocked(x, y)` é a única API de colisão exposta. Hoje ela testa 13 elipses hardcoded em `obstacles[]`: camas, sofás, mesa/cozinha, academia, frigobar e bancos/espreguiçadeira.
- O comentário do código já classifica piscina, confessionário, vassoura e banheiro como alvos de interação, não sólidos; cama/sofá/mesa/frigobar/academia bloqueiam passagem, mas não o clique de ação, que usa distância em `house_input`.

Em resumo: o movimento básico existe, mas a colisão é uma lista fixa de móveis, sem paredes, sem portas, sem limites reais do mapa e sem fonte de verdade em `MAPS/TERRAIN`.

## 2. Lacunas concretas rumo a jogável fiel

1. **Paredes ausentes.** `walk_blocked()` não consulta nenhum layer de parede/terreno. Participantes podem atravessar paredes e limites de cômodos. (inferência: `MAPS/TERRAIN` do DAT deve ser a fonte de verdade para células/áreas caminháveis.)
2. **Portas ausentes.** Não há estado de porta, bounds de porta nem regra de passagem. Uma porta fechada deveria bloquear; uma porta aberta deveria liberar passagem. Hoje portas não existem no modelo de colisão.
3. **Bounds arbitrários.** `WALK_MAX_X = 671.0f` e `WALK_MAX_Y = 479.0f` são constantes do código, não necessariamente dimensões reais do mapa DAT. (inferência: devem vir de `MAPS`.)
4. **Colisão hardcoded de móveis.** `obstacles[]` duplica/ancora dados de `house_objects.c`, mas pode divergir do DAT. A classificação sólido vs. alvo de interação também está fixa no código.
5. **Colisão pontual.** `walk_blocked()` testa apenas o ponto atual/destino. Com `dt` grande, o passo pode “tunelar” paredes finas ou móveis. (inferência: o original pode usar ponto/footprint; confirmar no DAT/decompilação.)
6. **Chegada permissiva em célula bloqueada.** A condição de chegada permite snap para `tx,ty` quando `!walk_blocked(tx,ty) || walk_blocked(x,y)`. Isso pode permitir entrar em área bloqueada se o participante já estiver bloqueado. Para paredes reais, isso é arriscado.
7. **Desvio local pode não contornar paredes longas.** Os ângulos fixos são suficientes para desviar de elipses pequenas, mas podem falhar em paredes/corredores. (inferência: se o DAT mostrar paredes complexas, pode ser necessário pathfinding; não adicionar sem evidência.)
8. **Separação pode empurrar para parede.** O código reverte o empurrão se o novo ponto ficar bloqueado, mas não resolve a sobreposição de outra forma; pode causar travamento/jitter.
9. **Reset global de slots.** Quando `last_count != g->participant_count`, `memset(ws, 0, ...)` apaga todos os alvos. Se a contagem mudar durante jogo, alvos ativos são perdidos.
10. **Sem integração com interação de portas.** `house_input` usa distância para ações, mas não há evidência no código atual de abrir/fechar porta antes de caminhar.
11. **Estado de participante.** `walk_order` força `PARTICIPANT_STATE_WALKING`; `walk_update` só retorna para `PARTICIPANT_STATE_ALIVE` se estava `WALKING`. Outros estados precisam ser validados contra regras do original. (inferência.)

## 3. Plano de implementação (itens independentes, um dono por arquivo)

### Item 1 — Colisão de terreno a partir de MAPS/TERRAIN
- **Dono/arquivo:** `src/terrain.c` (+ `include/terrain.h`, inferência de nomes)
- **Tarefa:** implementar consulta de bloqueio caminhável usando o layer `TERRAIN`/`MAPS` do DAT. Expor pelo menos `terrain_point_blocked(float x, float y)` e, se necessário, `terrain_clamp_point(float *x, float *y)`.
- **Critério:** nenhuma coordenada hardcoded de parede; toda decisão de bloqueio vem do DAT.
- **Dependência:** nenhuma.

### Item 2 — Dimensões e portas do mapa
- **Dono/arquivo:** `src/maps.c` (+ `include/maps.h`, inferência de nomes)
- **Tarefa:** expor dimensões reais do mapa (`maps_width()`, `maps_height()`) e estado/bounds de portas (`maps_door_is_open(id)`, `maps_door_bounds(...)` ou equivalente) conforme DAT.
- **Critério:** `WALK_MAX_X/Y` deixa de ser constante mágica e passa a usar dimensões de `MAPS`.
- **Dependência:** Item 1 para coordenadas consistentes.

### Item 3 — Classificação de objetos da casa
- **Dono/arquivo:** `src/house_objects.c` (+ `include/house_objects.h`)
- **Tarefa:** mover a lista de móveis/âncoras para este módulo e expor `house_object_blocks_point(x, y)` e `house_object_is_interaction_target(id/type)`. Manter piscina, confessionário, vassoura e banheiro como não sólidos, conforme comentário atual.
- **Critério:** `walk.c` não contém mais `Obstacle obstacles[]`.
- **Dependência:** Item 1 para não duplicar colisão de parede.

### Item 4 — Integração da colisão em `walk.c`
- **Dono/arquivo:** `src/walk.c` (+ `include/walk.h` se assinatura mudar)
- **Tarefa:** substituir `obstacles[]` por composição de `terrain_point_blocked()` + `house_object_blocks_point()` + estado de porta de `maps`. Atualizar `walk_blocked()` para ser a API única de bloqueio. Usar dimensões reais de `MAPS` no clamp de `walk_order()` e `walk_update()`.
- **Critério:** `walk_blocked()` reflete paredes, portas fechadas e móveis sólidos; portas abertas não bloqueiam.
- **Dependência:** Itens 1, 2 e 3.

### Item 5 — Interação com portas
- **Dono/arquivo:** `src/house_input.c`
- **Tarefa:** tratar clique/ação em porta conforme DAT/manual: abrir/fechar porta e só então permitir caminhada para o alvo, sem inventar nova mecânica. Manter uso de distância para ações já existente.
- **Critério:** participante não atravessa porta fechada; ação de porta atualiza o layer/estado consultado por `walk_blocked()`.
- **Dependência:** Item 2.

### Item 6 — Estado de porta no jogo, se exigido pelo DAT
- **Dono/arquivo:** `src/game.c` (+ `include/game.h`)
- **Tarefa:** adicionar campos de porta ao `GameState` somente se o DAT/manual exigir estado persistente no jogo. (inferência: pode ser suficiente manter estado em `maps.c`.)
- **Critério:** nenhuma mecânica nova além do que o original exigir.
- **Dependência:** Item 2.

### Item 7 — Testes de regressão
- **Dono/arquivo:** `tests/test_walk.c` (+ `tests/test_terrain.c`, `tests/test_maps.c`, `tests/test_house_objects.c`, conforme existência)
- **Tarefa:** cobrir colisão de parede, porta fechada/aberta, bounds reais, móveis sólidos, alvos não sólidos, separação e estados eliminados.
- **Critério:** asserts nomeados e reproduzíveis.

## 4. Testes selftest sugeridos (asserts nomeados)

### Terreno / mapa
- `assert_terrain_point_inside_wall_blocked`
- `assert_terrain_point_in_walkable_cell_not_blocked`
- `assert_maps_dimensions_match_dat`
- `assert_maps_closed_door_blocks_point`
- `assert_maps_open_door_does_not_block_point`

### Objetos da casa
- `assert_house_object_bed_blocks_point`
- `assert_house_object_sofa_blocks_point`
- `assert_house_object_table_blocks_point`
- `assert_house_object_fridge_blocks_point`
- `assert_house_object_gym_blocks_point`
- `assert_house_object_pool_is_not_solid`
- `assert_house_object_confessional_is_not_solid`
- `assert_house_object_broom_is_not_solid`
- `assert_house_object_bathroom_is_not_solid`

### Caminhada
- `assert_walk_blocked_wall_returns_true`
- `assert_walk_blocked_closed_door_returns_true`
- `assert_walk_blocked_open_door_returns_false`
- `assert_walk_target_clamped_to_map_bounds`
- `assert_walk_arrival_does_not_enter_solid`
- `assert_walk_order_sets_walking_state`
- `assert_walk_arrival_sets_alive_when_was_walking`
- `assert_walk_eliminated_participant_not_moved`
- `assert_walk_player_priority_in_separation`
- `assert_walk_separation_does_not_push_into_wall`
- `assert_walk_no_target_keeps_position`
- `assert_walk_reset_clears_targets`

### Interação
- `assert_house_input_door_action_updates_walkability`
- `assert_house_input_interaction_target_not_blocked_by_distance_rule`

Observação final: os nomes de arquivos de `MAPS/TERRAIN` são inferências baseadas na convenção do projeto e no comentário do código; devem ser validados no repositório antes da implementação. Nenhuma coordenada, texto ou mecânica adicional deve ser inventada: paredes, portas, bounds e classificação de móveis devem vir do DAT/manual/strings originais.