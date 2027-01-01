# Auditoria de `src/daycycle.c` (BBB 2002)

## (A) Correções seguras implementáveis já

### 1. Estouro de buffer em loops de participantes (eventos FESTA e ANJO)
- **Função**: `trigger_scheduled`  
- **Linha aproximada**: 85 (FESTA) e 105 (ANJO)  
- **Cenário que quebra**: `gs->participant_count > GAME_MAX_PARTICIPANTS` (ex.: 13 participantes com `GAME_MAX_PARTICIPANTS = 12`). No evento FESTA, `party_add_guest(i)` recebe índice fora do limite esperado pelo sistema de festa; no evento ANJO, a escrita `alive[count++]` estoura o array local `alive[GAME_MAX_PARTICIPANTS]`.  
- **Correção mínima em C**:
```c
/* No bloco FESTA */
int limit = gs->participant_count < GAME_MAX_PARTICIPANTS ? gs->participant_count : GAME_MAX_PARTICIPANTS;
for (int i = 0; i < limit; i++) {
    if (game_is_participant_active(i)) {
        party_add_guest(i);
    }
}

/* No bloco ANJO */
int alive[GAME_MAX_PARTICIPANTS];
int count = 0;
int limit = gs->participant_count < GAME_MAX_PARTICIPANTS ? gs->participant_count : GAME_MAX_PARTICIPANTS;
for (int i = 0; i < limit; i++) {
    if (game_is_participant_active(i)) {
        alive[count++] = i;
    }
}
```

### 2. Salto de tempo incorreto quando `step <= 0` em `daycycle_update`
- **Função**: `daycycle_update`  
- **Linha aproximada**: 180  
- **Cenário que quebra**: Erro de ponto flutuante faz `day_time >= boundary`, resultando `step = boundary - day_time <= 0`. O código define `step = PHASE_SECONDS` (60s), avançando `day_time` além do limite da fase atual e pulando fases ou disparando virada de dia prematuramente.  
- **Correção mínima em C**:
```c
float step = boundary - day_time;
if (step <= 0.0f) {
    /* Já estamos no/além do limite: processar transição imediatamente sem consumir 'remaining' */
    if (boundary < DAY_SECONDS) {
        day_time = boundary;
        DayPhase next_phase = phase_for_boundary(boundary);
        set_phase(next_phase);
        trigger_scheduled(next_phase);
    } else {
        game_advance_day();
        gs = game_get_state();
        if (gs && gs->current_day <= 0) gs->current_day = 1;
        party_end();
        bigfone_clear();
        day_time = 0.0f;
        reset_triggered();
        set_phase(DAY_PHASE_MORNING);
        trigger_scheduled(DAY_PHASE_MORNING);
    }
    continue; /* Reavalia limites com o mesmo 'remaining' */
}
if (step > remaining) step = remaining;
/* ... resto do loop inalterado ... */
```

### 3. Emissão de evento sem estado de jogo válido (`daycycle_emit`)
- **Função**: `daycycle_emit` → `fire_event`  
- **Linha aproximada**: 260 (`daycycle_emit`) e 15 (`fire_event`)  
- **Cenário que quebra**: `daycycle_emit` chamado antes de `game_init` (ou após `game_shutdown`); `fire_event` usa `day=1`, `phase=DAY_PHASE_MORNING` padrão, mas callbacks registrados podem assumir `GameState` válido e dereferenciar ponteiros nulos.  
- **Correção mínima em C**:
```c
void daycycle_emit(DaycycleEvent event)
{
    if (event < 0 || event >= DAYCYCLE_EVENT_COUNT) return;
    if (!game_get_state()) return;  /* Recusa entrada impossível: sem estado de jogo não há dia/fase válidos */
    fire_event(event);
}
```

---

## (B) Hipóteses sem evidência (precisam de headers/outros arquivos)

- **Tamanho de `triggered` inconsistente**: `triggered[DAYCYCLE_EVENT_COUNT]` acessado com índices até `DAYCYCLE_EVENT_ANGEL` (7). Se `DAYCYCLE_EVENT_COUNT < 8` em `daycycle.h`, há estouro. (inferência)
- **`game_advance_day` invalida ponteiro `gs`**: `daycycle_update` recaptura `gs` após chamar `game_advance_day`; se a função realocar `GameState`, o `gs` antigo torna-se dangling. (inferência)
- **Falhas silenciosas em `party_start`/`bigfone_ring`/`angel_grant`**: Retornos não verificados (exceto `party_start` no FESTA). Se falharem, o evento ainda é disparado via `fire_event`. (inferência)
- **Deriva de ponto flutuante acumulada**: `day_time` incrementado repetidamente em `daycycle_update`; após muitos ciclos, erro acumulado pode desalinhar fronteiras de fase. (inferência)
- **Eventos de fase inicial não disparados**: `daycycle_init` e `daycycle_restore` definem fase MANHÃ mas não chamam `trigger_scheduled(DAY_PHASE_MORNING)`; desafio do líder em quinta-feira (dia>7) só dispararia na próxima virada de dia. (inferência)
- **Duplicatas em `daycycle_register_callback`**: Mesma combinação `cb`+`user_data` pode ser registrada múltiplas vezes, disparando o callback várias vezes por evento. (inferência)
- **`game_get_day_of_week` fora de faixa**: Usado em comparações `== 2,3,4,6`; se retornar valor inválido (ex.: -1 ou 7), condições falham silenciosamente. (inferência)