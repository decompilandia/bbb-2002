# Auditoria de `game.c` — máquina de estados e temporada completa

## Evidências analisadas

- `game_init()` inicializa `current_day = 1`, `current_phase = DAY_PHASE_MORNING`, `active_participant_id = -1`.
- `game_update()` incrementa `day_tick` e chama `game_advance_phase()` a cada `TICKS_PER_PHASE` (10).
- `game_advance_phase()` avança `(phase + 1) % DAY_PHASE_COUNT`; ao voltar de `DAY_PHASE_ELIMINATION` para `DAY_PHASE_MORNING`, chama `game_advance_day()`.
- `game_advance_day()` incrementa `current_day`, reseta fase/tick e incrementa `days_in_game` dos vivos.
- `game_is_paredao_day()` retorna `game_get_day_of_week() == 0`.
- `game_get_day_of_week()` retorna `((current_day + 1) % 7)`.
- `game_start_voting()` ativa `elimination_active`, define indicados, zera `votes_cast` e `votes_received` apenas dos indicados.
- `game_cast_vote()` valida votante, indicado e estado, incrementa `votes_received`/`votes_cast`.
- `game_resolve_elimination()` escolhe o indicado com mais votos e marca `PARTICIPANT_STATE_ELIMINATED`.
- `game_simulate_week()` simula 7 dias, dispara Paredão na fase `DAY_PHASE_NIGHT` se `alive > 2`, seleciona os 2 primeiros vivos como indicados, vota e elimina.
- `game_start_new()` adiciona 12 participantes via `roster_get(i)`.

## Máquina de estados observada

```text
Morning -> Afternoon -> Evening -> Night -> Elimination -> Morning (novo dia)
```

O ciclo diário funciona, mas a fase `Elimination` não executa votação automaticamente; a votação é disparada externamente na fase `Night` em dia de Paredão. A temporada completa não tem condição de vitória nem parada determinística.

## Gaps ordenados por impacto jogável

1. **Calendário de Paredão com off-by-one (alto)**  
   Evidência: `game_get_day_of_week()` usa `(current_day + 1) % 7`, enquanto o comentário diz Paredão aos domingos nos dias 7, 14, 21.  
   Impacto: com dia 1, o domingo cai no dia 6, não no dia 7; consumidores que esperam domingo no dia 7 nunca veem Paredão no dia esperado.  
   Correção: usar `current_day % 7`.

2. **Sem fim de temporada / beco com 2 vivos (alto)**  
   Evidência: `game_simulate_week()` só elimina se `alive > 2`; não existe `game_is_season_over()` nem `game_get_winner()`.  
   Impacto: com 2 participantes vivos, nenhuma eliminação ocorre e a temporada não termina.  
   Correção: permitir eliminação enquanto `alive > 1` e adicionar condição de vitória com 1 vivo.

3. **Votação sem validação robusta de indicados (alto)**  
   Evidência: `game_start_voting()` não valida `nom1`, `nom2`, `nom3`, nem se estão vivos/distintos.  
   Impacto: indicados inválidos podem ativar votação e levar `game_resolve_elimination()` / `game_get_voting_results()` a acessar `participants[-1]` ou índice inválido.  
   Correção: validar antes de ativar; se inválido, manter `elimination_active = false`.

4. **Votos duplicados não são impedidos (médio/alto)**  
   Evidência: `game_cast_vote()` não registra quem já votou.  
   Impacto: um mesmo participante pode votar várias vezes, distorcendo o Paredão.  
   Correção: usar bit em `Participant.flags` para marcar voto da rodada, resetado em `game_start_voting()` e `game_advance_day()`.

5. **`active_participant_id` pode apontar para eliminado (médio)**  
   Evidência: `game_remove_participant()` e `game_resolve_elimination()` marcam eliminado, mas não atualizam `active_participant_id`.  
   Impacto: lógica/UI pode operar sobre participante eliminado.  
   Correção: ao eliminar, mover `active_participant_id` para o próximo vivo ou `-1`.

6. **Votação ativa pode persistir entre dias (médio)**  
   Evidência: `game_advance_day()` não limpa `g_game.voting`.  
   Impacto: uma votação não resolvida pode vazar para a semana seguinte.  
   Correção: limpar `voting` e `votes_received` em `game_advance_day()`.

7. **`game_start_new()` não trata `roster_get()` nulo (médio, inferência)**  
   Evidência: `roster_get(i)->name` é usado sem verificação.  
   Impacto: crash se o roster tiver menos de 12 entradas.  
   Correção: verificar ponteiro antes de usar.

8. **`game_simulate_week()` usa nomes locais inconsistentes com roster (baixo/médio)**  
   Evidência: adiciona `roster_get(i)->name`, mas imprime array local `names[]`.  
   Impacto: saída de simulação pode não corresponder aos participantes reais.  
   Correção: imprimir `g_game.participants[id].name`.

9. **`game_update()` ignora `dt` (baixo)**  
   Evidência: `(void)dt;`.  
   Impacto: não é beco sem saída, mas impede temporização real; aceitável para simulação por ticks.

10. **Desempate simplificado (baixo)**  
    Evidência: `tie_count` é calculado, mas o eliminado permanece o primeiro com máximo.  
    Impacto: comportamento determinístico, não necessariamente incorreto para protótipo.

## Patch C mínimo pronto para aplicar

### `game.h` — adicionar declarações

```c
bool game_is_season_over(void);
int game_get_winner(void);
void game_simulate_season(int max_weeks);
```

### `game.c` — correções

```c
int game_get_day_of_week(void)
{
    return (g_game.current_day % 7);
}

