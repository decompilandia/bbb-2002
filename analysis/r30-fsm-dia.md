# Relatório BBB 2002 — FSM / ciclo de dia-semana

## 1. Lacunas reais deste arquivo rumo a jogável

- **Janela SDL / loop principal**: `fsm.c` não cria janela, renderer, loop de eventos nem frame pacing; `fsm_handle_key/mouse` são placeholders. O macro `BBB_SDL_STUB` apenas permite compilar sem SDL, mas não entrega jogabilidade.
- **Casa / mapa**: não há geometria de casa, cômodos, colisão, portas ou destinos semânticos; `x/y/target_x/target_y` são coordenadas arbitrárias e o movimento é uma interpolação simples.
- **Participantes**: existem 12 slots, mas não há nomes, status ativo/eliminado, líder, imunidade, grupos ou persistência de relações além de `relationship_scores[12]` não usado.
- **Paredão**: não existe seleção de paredão, votação, contagem, eliminação semanal nem transição de semana.
- **Áudio**: nenhum subsistema de áudio, efeitos ou música.
- **Save**: nenhum save/load, serialização ou checkpoint.
- **FSM social**: os 32 estados sociais existem, mas o ciclo de jogo (menu → casa → prova → paredão → eliminação → final) não existe; `FSM_ST_DYING` é efetivamente terminal e não há garantia de ausência de estados mortos no nível de jogo. A FSM social continua útil, mas não governa a partida.

## 2. Patch de código C

Substituir `src/fsm.c` pelo conteúdo abaixo. Ele mantém a FSM social existente, adiciona um ciclo de jogo por fases, rastreia participantes ativos, seleciona paredão, elimina um participante por semana e chega ao final sem estados mortos (há `default` com fallback para `MENU`).

```c
/*
 * BBB 2002 FSM (Finite State Machine)
 * Social FSM (32 states) + game day/week cycle.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "fsm.h"
#include "needs.h"

/* FSM States from decomp (FSM_ST_*) */
typedef enum {
    FSM_ST_DEFAULT,
    FSM_ST_WALK,
    FSM_ST_WALK_PERSON,
    FSM_ST_GOTOPERSON,
    FSM_ST_TALKING,
    FSM_ST_LISTENING,
    FSM_ST_GOSSIP,
    FSM_ST_FLIRTING,
    FSM_ST_SWEAR,
    FSM_ST_DANCING,
    FSM_ST_JOKING,
    FSM_ST_KISSING_NO,
    FSM_ST_KISSING_YES,
    FSM_ST_CONSPIRACY_NO,
    FSM_ST_CONSPIRACY_YES,
    FSM_ST_RECONCILE_NO,
    FSM_ST_RECONCILE_YES,
    FSM_ST_BREAK_WRONG,
    FSM_ST_BREAK_CORRECT,
    FSM_ST_PRAISE_SWEEP,
    FSM_ST_PRAISE_COOK,
    FSM_ST_EAT,
    FSM_ST_SLEEP,
    FSM_ST_SHIT,
    FSM_ST_WASH,
    FSM_ST_BATH,
    FSM_ST_SWIM,
    FSM_ST_EXERCISE,
    FSM_ST_SIT,
    FSM_ST_SWEEPING,
    FSM_ST_COOKING,
    FSM_ST_STEAL,
    FSM_ST_CONFESS,
    FSM_ST_DYING,
    FSM_ST_COUNT
} F