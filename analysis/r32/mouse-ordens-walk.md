# rodada 32 - mouse-ordens-walk (beam)

TAREFA: clique na casa: selecionar participante, clicar no chao manda andar (walk_order), clicar em outro conversa (relations_conversation + eventlog + audio clique). Entregue a cola entre house_input e walk/relations/eventlog/audio.

---

```c
#include "game.h"
#include "house_input.h"
#include "walk.h"
#include "relations.h"
#include "eventlog.h"
#include "audio_events.h"

static int participant_at(int x, int y)
{
    GameState *gs = game_get_state();
    if (!gs) return -1;

    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;

        long dx = (long)x - p->x;
        long dy = (long)y - p->y;
        if (dx * dx + dy * dy <=
            (long)HOUSE_INPUT_SELECT_RADIUS * HOUSE_INPUT_SELECT_RADIUS)
            return i;
    }
    return -1;
}

static int participant_index(const Participant *target)
{
    if (!target) return -1;

    GameState *gs = game_get_state();
    if (!gs) return -1;

    for (int i = 0; i < gs->participant_count; ++i) {
        if (&gs->participants[i] == target ||
            gs->participants[i].id == target->id)
            return i;
    }
    return -1;
}

void house_input_handle_click(int x, int y)
{
    GameState *gs = game_get_state();
    int clicked = participant_at(x, y);

    Participant *before = house_input_selected();
    int before_idx = participant_index(before);

    house_input_click(x, y);

    Participant *after = house_input_selected();
    int after_idx = participant_index(after);

    audio_event(AUDIO_EV_CLICK);

    if (clicked < 0) {
        if (after_idx >= 0) {
            walk_order(after_idx, x, y);
            if (gs)
                eventlog_addf(gs->current_day, 0,
                              "participante %d caminha para %d,%d",
                              after_idx, x, y);
        }
    } else if (before_idx >= 0 && before_idx != clicked) {
        relations_conversation(before_idx, clicked,
                              RELATIONS_CONVERSATION_DELTA);

        const char *name_a = before ? before->name : "?";
        const char *name_b = (gs && clicked >= 0 &&
                              clicked < gs->participant_count)
                                 ? gs->participants[clicked].name
                                 : "?";

        if (gs)
            eventlog_addf(gs->current_day, 0, "%s conversa com %s",
                          name_a, name_b);
    }
}
```

Cole assim:

1. init: depois de `game_init(); relations_init(); eventlog_init(); audio_events_init();` chame `house_input_init();`
2. update: em `game_update(dt)` ou no loop principal: `house_input_update(dt); walk_update(dt);`
3. evento: em `handle_event`, em `SDL_MOUSEBUTTONDOWN`: `house_input_handle_click(e.button.x, e.button.y);`
4. render: opcional, em `render()`: `eventlog_render_last(8, 8, 8, 0xFFFF);`
5. shutdown: antes de `game_shutdown();`: `house_input_shutdown();`
