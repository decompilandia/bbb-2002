# Auditoria de `src/autonomy.c` — BBB 2002

## (A) Correções seguras implementáveis já

| # | Função | Linha aprox. | Cenário que quebra | Correção mínima (C) |
|---|--------|--------------|---------------------|----------------------|
| 1 | `autonomy_fsm_state` | 260 | `id` entre 12 e 15 (inclusive) lê fora de `actors[GAME_MAX_PARTICIPANTS]` (tamanho 12). | `return id>=0 && id<GAME_MAX_PARTICIPANTS ? actors[id].fsm : "DEFAULT";` |
| 2 | `valid` | 45 | `game_get_state()->participant_count` > `GAME_MAX_PARTICIPANTS` permite `id` ≥ 12 → acesso fora de `actors`, `simulation_needs()`, `witnessed[][]`. | `return id>=0 && id<GAME_MAX_PARTICIPANTS && id<game_get_state()->participant_count && game_is_participant_active(id);` |
| 3 | `witness` | 115 | `GAME_MAX_PARTICIPANTS` ≠ 12: laço fixo 12 ignora participantes válidos ou acessa `witnessed[i][offender]` com `offender` ≥ 12. | `for(int i=0;i<game_get_state()->participant_count;i++)` (ou `GAME_MAX_PARTICIPANTS`). |
| 4 | `autonomy_action_available` | 145 | Mesmo laço fixo 12 na verificação da ação 389 (GOSSIP). | `for(int j=0;j<game_get_state()->participant_count;j++)` |
| 5 | `social_result` | 215 | Laço fixo 12 na ação 389 (GOSSIP) ao limpar `witnessed[id][j]`. | `for(int j=0;j<game_get_state()->participant_count;j++)` |
| 6 | `autonomy_order` | 185 | `rooms_get(dest[activity])` pode retornar `NULL` (RoomId inválido) → desreferência em `r->x`. | `const RoomInfo *r=rooms_get(dest[activity]); if(!r) return;` |
| 7 | `notice` | 50 | Chamada com `msg == NULL` (ex.: `simulation_table_message()` hipoteticamente nulo) → `eventlog_add` recebe ponteiro nulo. | `static void notice(const char *msg){ if(msg) eventlog_add(game_get_day(),(int)(daycycle_get_time()/10+6)%24,msg); }` |
| 8 | `object_effect` (caso 408/412/414) | 310, 330 | `simulation_table_busy_message()` / `simulation_table_message()` podem retornar `NULL`; `abort_object` já guarda, mas `notice` direto em `object_effect` (linha 340) não. | `const char *m=simulation_table_message(); if(m) notice(m);` |
| 9 | `autonomy_actor_update` | 380 | `needs_get_urgent(n)` pode retornar valor >4; `autonomy_order` valida, mas `action` usado antes em `if(action==3)` sem validação. | `int action=urgent; if(action<0||action>4) action=0;` (ou `rand()%5`). |
|10| `low_need` | 70 | `simulation_needs()[id]` assume array de tamanho `GAME_MAX_PARTICIPANTS`; `valid` já corrigido no item 2 resolve. | (Nenhuma mudança extra; depende do item 2.) |

## (B) Hipóteses sem evidência no código fornecido

| # | Função / Área | Suposição | Por que não há evidência |
|---|---------------|-----------|--------------------------|
| 1 | `rooms_get` | Retorna `NULL` para `ROOM_COZINHA` etc. | Todos os `RoomId` usados são constantes conhecidas; o módulo `rooms` provavelmente garante existência. |
| 2 | `simulation_table_message` / `simulation_table_busy_message` | Podem retornar `NULL`. | Não há assinatura nem uso de retorno nulo em outros pontos; `abort_object` já testa `if(msg)`. |
| 3 | `daycycle_get_time` | Valor negativo ou > 24*60*10. | Módulo `daycycle` não mostrado; aritmética `%24` sugere faixa controlada. |
| 4 | `participant_count` > `GAME_MAX_PARTICIPANTS` | Array `actors` dimensionado para 12, mas estado do jogo permite mais. | `GAME_MAX_PARTICIPANTS` provavelmente 12; `roster` e `relations` usam 12 fixo. |
| 5 | `simulation_player()` | Retorna -1 quando não há jogador humano. | `valid(-1)` falha e `autonomy_actor_update` retorna cedo; nenhum crash observado. |
| 6 | `pool_swim_update` / `pool_area_set` | Ponteiros inválidos ou `PoolArea` mal inicializado. | Código usa variáveis locais estáticas; `pool_area_set` recebe constantes. |
| 7 | `eventlog_add` / `eventlog_addf` | Estouro de buffer interno com strings longas. | Strings formatadas vêm de `menu_get_string` (tabelas fixas) e nomes de participantes (limitados). |
| 8 | `relations_get_state()->witnessed` | Segunda dimensão < `GAME_MAX_PARTICIPANTS`. | Inicialização não mostrada; laços fixos 12 sugerem tamanho 12. |
| 9 | `simulation_cook_table`, `simulation_eat_table`, `simulation_steal_table` | Retornam `false` mesmo com mesa livre/ocupada. | Lógica de mesa não exposta; uso condicional parece consistente. |
|10| `autonomy_update` | Atualiza apenas o jogador; demais atores atualizados externamente. | Função pública `autonomy_actor_update` existe; `autonomy_update` pode ser legado ou para modo espectador. |

---

**Nota**: Todas as correções em (A) apenas recusam entradas impossíveis (índices fora do array, ponteiros nulos, limites hardcoded inconsistentes) sem alterar regras de jogo, FSM ou balanceamento.