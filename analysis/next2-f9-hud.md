# Relatório — Frente 9: HUD fiel (foto do jogador e painel de ações completo)

## 1. Estado atual do que já existe

O módulo `hud.c` já implementa uma HUD 2D funcional, com barra superior, painel inferior “AO VIVO”, retrato do participante selecionado, barras de necessidades, botões de ação, log de eventos e overlay de relações.

Pontos já presentes no código embutido:

- Inicialização/encerramento:
  - `hud_init()` chama `window_init()` e armazena `initialized`.
  - `hud_shutdown()` limpa `initialized` e `live_needs`.
- Estado global da HUD:
  - `hud_set_status(const Needs *needs, int leader_id, int game_speed)` armazena `live_needs`, `leader`, `speed`.
  - `show_relations` controlado por `hud_toggle_relations()`.
- Barra superior em `hud_render(int selected)`:
  - desenha fundo `window_draw_rect(0, 0, 640, 37, ...)`;
  - exibe dia com `gs->current_day`;
  - exibe dia da semana via `game_get_day_of_week()`;
  - exibe hora/minuto via `daycycle_get_time()`;
  - exibe fase via `gs->current_phase` e vivos via `game_get_alive_count()`;
  - exibe líder da semana via `leader` e `gs->participants[leader].name`, com fallback `"A definir"`;
  - exibe velocidade/pausa via `speed` e `gs->paused`;
  - exibe dica de controles conforme `house_view_overview()`.
- Painel inferior:
  - `artwork_region(27, 0, 0, 640, 128, 0, 368, 640, 112)`;
  - retângulos de painel em `115,375` e `315,375`;
  - texto `"AO VIVO"`.
- Participante selecionado:
  - `selected` é sobrescrito por `simulation_player()`;
  - há fallback para o primeiro participante ativo se inválido;
  - desenha retângulo `120,380,35,35`;
  - desenha retrato com `artwork_portrait(selected % 12, 121, 381, 33, 33)`;
  - exibe nome via `gs->participants[selected].name`;
  - exibe atividade via `autonomy_activity_name(selected)`;
  - exibe traço/popularidade via `menu_get_string(90 + simulation_trait(selected))` e `simulation_popularity(selected)`.
- Botões de ação atuais:
  - array hardcoded `{"Comer", "Dormir", "Banho", "Papo", "Pisc."}`;
  - 5 botões desenhados em `120 + i*38`, tamanho `36x15`.
- Necessidades:
  - `need_bar()` desenha rótulo, fundo, barra colorida e percentual;
  - cores por faixa: `<25`, `<50`, caso contrário;
  - valores clampados entre `0` e `100`;
  - barras para `acceptance`, `fun`, `sleep`, `hunger`, `hygiene`, se `live_needs` existir.
- Eventos:
  - dois textos de `eventlog_get_text()`;
  - truncamento por `font_measure_text()`.
- Relações:
  - overlay condicionado a `show_relations && selected >= 0`;
  - lista participantes ativos, exceto `selected`;
  - exibe afinidade via `relations_get_affinity()` e aliança via `relations_are_allied()`.

## 2. Lacunas concretas rumo a HUD fiel

1. **Foto/retrato do jogador pode estar usando índice incorreto (inferência).**  
   O código usa `artwork_portrait(selected % 12, ...)`. Isso assume que o índice visual do participante é `id % 12`. Se `Participant` tiver campo próprio de retrato/foto, ou se a tabela original de assets usar outro mapeamento, o retrato exibido pode ser errado. É necessário verificar a struct `Participant` e a API de `artwork`.

2. **Tamanho/posicionamento da foto pode não corresponder ao original (inferência).**  
   O retrato atual é `33x33` em `121,381`. O painel reserva `35x35`. Se o original usar foto maior, ícone de participante ou moldura específica, o layout atual é apenas aproximação.

3. **Painel de ações está incompleto.**  
   Existem apenas 5 botões: `"Comer"`, `"Dormir"`, `"Banho"`, `"Papo"`, `"Pisc."`. O painel completo provavelmente exige mais ações, mas os nomes exatos devem vir de strings/manual/DAT do original. Os rótulos atuais são hardcoded e incluem abreviação (`"Pisc."`), o que precisa ser validado.

4. **Botões não têm estado visual de disponibilidade/seleção (inferência).**  
   O código desenha todos os botões com a mesma cor `0x294b`. Não há destaque para botão ativo, desabilitado, cooldown, ou ação em andamento.

5. **Não há dispatch de ação visível em `hud.c`.**  
   A HUD desenha botões, mas não há hit-test, callback ou mapeamento de clique para ação no trecho embutido. A integração com entrada/mouse pode estar em outro módulo, mas isso precisa ser confirmado.

6. **`hud_render(int selected)` ignora o parâmetro recebido.**  
   O valor é imediatamente substituído por `simulation_player()`. Isso pode ser intencional, porque o texto de evento diz “Você é seu participante”, mas torna o parâmetro morto e a API ambígua.

7. **Dependência de `live_needs` sem fallback.**  
   Se `live_needs == NULL`, as barras simplesmente não são desenhadas. Não há indicação de estado inválido ou fallback.

8. **Rótulos de necessidades são hardcoded.**  
   `"Aceitação"`, `"Motivação"`, `"Energia"`, `"Alimentação"`, `"Higiene"` precisam ser conferidos com strings originais. A ordem e nomenclatura podem diferir.

9. **Overlay de relações pode ser incompleto (inferência).**  
   Exibe apenas afinidade numérica e texto `"Alianca"`. O original pode ter mais categorias, ícones ou estados de relação.

10. **Truncamento de texto é manual e frágil.**  
    O segundo evento usa `%.78s` e depois remove caracteres até caber. Isso pode cortar UTF-8 no meio se não houver cuidado; o primeiro evento já tenta evitar corte em bytes de continuação.

11. **Uso de `artwork_region(27, ...)` não está explicado no trecho.**  
    A chamada parece selecionar uma região de artwork, mas seu significado exato depende de `artwork.h`/`artwork.c`, não embutido aqui.

## 3. Plano de implementação (itens independentes, um dono por arquivo)

1. **Dono: `hud.c` — normalizar seleção e retrato do jogador.**  
   Arquivos a tocar: `hud.c`, possivelmente `hud.h`.  
   Ação: manter `selected = simulation_player()` apenas se for regra confirmada; caso contrário, usar o parâmetro e validar limites. Substituir `selected % 12` por índice de retrato do `Participant`, se existir, com fallback seguro. Garantir que `artwork_portrait()` receba índice válido.

2. **Dono: `hud.c` — redesenhar painel de ações completo.**  
   Arquivos a tocar: `hud.c`.  
   Ação: substituir array fixo de 5 strings por tabela de ações configurável; desenhar todos os botões do painel; adicionar estados visuais (normal, ativo, desabilitado) sem inventar novos nomes até validar strings originais.

3. **Dono: `menu.c` — mapear rótulos de ações e necessidades.**  
   Arquivos a tocar: `menu.c`, `menu.h`.  
   Ação: expor índices/strings de ações e necessidades a partir da tabela original; evitar literais hardcoded em `hud.c`. Usar `menu_get_string()` como já ocorre para traço.

4. **Dono: `game.c` — dispatch e validação de ações.**  
   Arquivos a tocar: `game.c`, `game.h`.  
   Ação: implementar função de execução de ação por índice/botão, validando participante ativo, fase, local e necessidades. Retornar sucesso/falha para feedback no HUD.

5. **Dono: `simulation.c` — exposição de dados do jogador.**  
   Arquivos a tocar: `simulation.c`, `simulation.h`.  
   Ação: garantir `simulation_player()`, `simulation_trait()`, `simulation_popularity()` estáveis e documentar se o jogador é sempre o participante controlado. Se houver campo de foto/retrato, expor acesso seguro.

6. **Dono: `artwork.c` — API de retrato/foto.**  
   Arquivos a tocar: `artwork.c`, `artwork.h`.  
   Ação: confirmar assinatura e limites de `artwork_portrait()` e `artwork_region()`; adicionar helper se necessário para foto do jogador, sem inventar nomes públicos não validados.

7. **Dono: `needs.c` — fonte e atualização de `live_needs`.**  
   Arquivos a tocar: `needs.c`, `needs.h`.  
   Ação: garantir que `hud_set_status()` receba ponteiro válido e atualizado; definir comportamento quando `live_needs == NULL` (ocultar barras ou exibir estado neutro).

8. **Dono: `window.c` — entrada e hit-test de botões.**  
   Arquivos a tocar: `window.c`, `window.h`.  
   Ação: se o original usa mouse/clique, implementar hit-test para retângulos de botões e repassar ação para `game.c`. Manter desenho em `hud.c`.

9. **Dono: `eventlog.c` — feedback de ações.**  
   Arquivos a tocar: `eventlog.c`, `eventlog.h`.  
   Ação: adicionar mensagens de resultado de ação, se existirem no original, e garantir que `hud_render()` as exiba sem truncamento incorreto.

10. **Dono: `relations.c` — dados completos de relação.**  
    Arquivos a tocar: `relations.c`, `relations.h`.  
    Ação: expor categorias/estados adicionais necessários ao overlay, se confirmados pelo original, mantendo `relations_get_affinity()` e `relations_are_allied()`.

## 4. Testes de selftest sugeridos (asserts nomeados)

- `assert_hud_init_propagates_window_init`
- `assert_hud_shutdown_clears_initialized_and_live_needs`
- `assert_hud_set_status_stores_needs_leader_speed`
- `assert_hud_render_with_null_game_does_not_crash`
- `assert_hud_render_with_null_live_needs_skips_need_bars`
- `assert_hud_render_invalid_selected_falls_back_to_first_active`
- `assert_hud_render_uses_simulation_player_when_enabled`
- `assert_hud_portrait_index_is_within_artwork_bounds`
- `assert_hud_action_button_count_matches_original_table`
- `assert_hud_action_labels_come_from_menu_strings`
- `assert_hud_need_bar_clamps_below_zero`
- `assert_hud_need_bar_clamps_above_one_hundred`
- `assert_hud_need_bar_color_thresholds`
- `assert_hud_event_first_line_truncates_without_splitting_utf8`
- `assert_hud_event_second_line_fits_width`
- `assert_hud_relations_overlay_hidden_by_default`
- `assert_hud_relations_toggle_changes_visibility`
- `assert_hud_relations_overlay_lists_only_active_participants`
- `assert_hud_leader_fallback_when_invalid`
- `assert_hud_speed_display_reflects_paused_state`
- `assert_hud_action_dispatch_rejects_inactive_participant` (inferência, depende de `game.c`)

---

## 5. Implementação entregue (Frente 9)

### 5.1 Evidências usadas
- **Manual HTML local**: `Big Brother Brasil/Manual/jogando.htm` — interface A–K;
  D = foto do jogador, E = características (5 medidores), F = popularidade,
  G = relacionamentos, I = Ajuda, J = Menu; imagens `jog01.jpg`/`jog02.jpg`.
- **STRINGS** (`extracted/strings.txt` / `src/original_strings.h`):
  - 300 `Dia`; 301..307 dias da semana (texto completo, com acento);
  - 308 `Popularidade`; 309 `Características`; 310 `Relacionamentos`;
  - 311 `Jogo Pausado` / 312 `Jogo Despausado`;
  - 349 `Ajuda`; 350 `Menu`;
  - 355/357/359/361/363 títulos dos cinco medidores;
  - 450 `%sLíder da Semana` (prefixo vazio);
  - 457 `%sRelacionamento: %d`;
  - ações sociais 380..392 e ações de objeto 399..416.
- **GRAPH** (`BBB.DAT`): imagem 27 = HUD original 640x128 (logo, caixa de
  dia/barra, cartão da foto, 5 ícones/barras, grade 6x2, botões e minimapa);
  atlas 31 = 12 retratos 78x78; imagem 33 = ícone de fechar do painel.

### 5.2 `src/hud.c` / `src/hud.h` (dono: HUD)
- Fundo original `artwork_region(27, 0,0,640,128, 0,368,640,112)` mantido;
  removidos os retângulos opacos que cobriam a arte e os botões inventados
  `Comer/Dormir/Banho/Papo/Pisc.` (não existem no HUD original; ações só no
  menu de clique do manual, item B).
- **Foto do jogador**: `hud_portrait_index()` usa o id 0..11 do participante
  e `artwork_portrait` no cartão do asset 27, em vez de `selected % 12`.
- **Textos**: dia/dia-da-semana, líder, pausa, popularidade, cabeçalhos,
  botões Ajuda/Menu e overlay de relações usam `menu_get_string()`; nenhum
  literal de tela novo em `hud.c` (fallback de evento vazio, sem frase
  inventada). Barras de características desenhadas nas cinco janelas do
  asset; relação usa STRING 457.
- **Relacionamentos**: grade 6x2 do asset preenchida com os retratos dos
  demais participantes ativos; overlay `R` permanece.
- **Inferências marcadas**: nomes dos dias/títulos vêm da tabela; a posição
  exata em pixels foi medida sobre a imagem GRAPH 27; pausa só desenha
  STRING 311 quando `gs->paused`.

### 5.3 `src/house_input.c` / `.h`, `src/house_objects.*`, `src/main.c`
- **Painel de ações completo** (manual item B): alvo participante mostra as
  13 ações sociais 380..392; alvos objetos cobrem todas as 18 ações 399..416.
  Vassoura agrupa Varrer/Varrer Sala/Cozinha/Quarto Azul/Quarto Amarelo/
  Banheiro (401..406); Piscina mostra Nadar/Entrar (415/416); Banheiro
  Ir ao Banheiro/Tomar Banho/Lavar Roupa (410/411/409).
- Título de objeto usa STRING 350 `Menu` (nome do objeto não existe na
  tabela de strings); título de participante é o nome do personagem. Botão
  fechar desenhado com o ícone original GRAPH 33, removendo o literal `"X"`.
- `src/autonomy.c`: 402..406 no estado `SWEEPING` (mesmo efeito de 401/403)
  e 416 no estado `SWIMMING` (mesmo caminho de 415). **Inferência** para 416:
  a tabela só tem `Entrar` (416) e o estado literal de status `Nadando na
  piscina` (469); não há evidência de efeito numérico distinto de 415.
- `src/main.c`: removido o hit-test dos 5 botões falsos do HUD inferior; o
  menu de ações continua sendo aberto por clique em personagem/objeto.
- Novas consultas de teste: `house_input_action_count/id/label`.

### 5.4 Verificação
- `make` com `-Wall -Wextra`: sem avisos.
- `./bbb --selftest`: **107 passed, 0 failed** (novos asserts de strings,
  foto 0..11, 13 ações sociais, cobertura 399..416 e FSM 402/416).
- `make visual-test`: verde (pixel da barra de Alimentação atualizado para o
  slot original em `tools/visual_check.c`).
- Screenshots olhados: `--screenshot` do HUD e harness local de painel de
  ações (participante com 13 linhas e Vassoura com 6 linhas, sem corte).