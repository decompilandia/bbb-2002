#include "dialogue.h"
#include "talk.h"
#include "game.h"
#include "window.h"
#include "font.h"
#include "house_view.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

static DialogueBubble g_bubbles[DIALOGUE_MAX_BUBBLES];
static int g_count;
static int g_speaker_group[GAME_MAX_PARTICIPANTS];

bool dialogue_init(void)
{
    memset(g_bubbles, 0, sizeof(g_bubbles));
    g_count = 0;
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++)
        g_speaker_group[i] = -1;
    if (!talk_loaded() && !talk_init())
        return false;
    return true;
}

void dialogue_shutdown(void)
{
    dialogue_clear();
}

void dialogue_clear(void)
{
    g_count = 0;
    memset(g_bubbles, 0, sizeof(g_bubbles));
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++)
        g_speaker_group[i] = -1;
}

static int group_for(int speaker)
{
    if (speaker < 0 || speaker >= GAME_MAX_PARTICIPANTS)
        return talk_pick_group();
    if (g_speaker_group[speaker] < 0)
        g_speaker_group[speaker] = talk_pick_group();
    return g_speaker_group[speaker];
}

static bool append_bubble(int speaker, int target, int action, int string_id,
                          float seconds)
{
    if (speaker < 0 || speaker >= GAME_MAX_PARTICIPANTS)
        return false;
    if (target < -1 || target >= GAME_MAX_PARTICIPANTS)
        return false;
    const char *text = talk_string(string_id);
    if (!text || !*text)
        return false;
    if (!isfinite(seconds) || seconds <= 0.0f)
        seconds = DIALOGUE_DEFAULT_SECONDS;
    if (g_count >= DIALOGUE_MAX_BUBBLES) {
        /* Drop the oldest bubble, keeping chronological order. */
        memmove(&g_bubbles[0], &g_bubbles[1],
                sizeof(g_bubbles[0]) * (DIALOGUE_MAX_BUBBLES - 1));
        g_count = DIALOGUE_MAX_BUBBLES - 1;
    }
    DialogueBubble *b = &g_bubbles[g_count++];
    memset(b, 0, sizeof(*b));
    b->speaker = speaker;
    b->target = target;
    b->action = action;
    b->string_id = string_id;
    b->remaining = seconds;
    snprintf(b->text, sizeof(b->text), "%s", text);
    int group = group_for(speaker);
    b->group = group;
    b->frame = talk_select_frame(group);
    return true;
}

bool dialogue_say(int speaker, int string_id, float seconds)
{
    return append_bubble(speaker, -1, -1, string_id, seconds);
}

bool dialogue_interact(int speaker, int target, int action, bool accepted)
{
    if (action < 380 || action > 392)
        return false;
    const char *line = talk_string(action);
    if (!line || !*line)
        return false;
    if (!append_bubble(speaker, target, action, action, DIALOGUE_DEFAULT_SECONDS))
        return false;
    if (target >= 0 && target != speaker) {
        int reply = accepted ? 335 : 336; /* STRINGS "Sim" / "Não" */
        if (talk_string(reply))
            append_bubble(target, speaker, action, reply,
                          DIALOGUE_DEFAULT_SECONDS);
    }
    return true;
}

void dialogue_update(float dt)
{
    if (!isfinite(dt) || dt <= 0.0f || !g_count)
        return;
    int keep = 0;
    for (int i = 0; i < g_count; i++) {
        g_bubbles[i].remaining -= dt;
        if (g_bubbles[i].remaining > 0.0f) {
            if (keep != i)
                g_bubbles[keep] = g_bubbles[i];
            keep++;
        }
    }
    g_count = keep;
}

int dialogue_count(void) { return g_count; }

const DialogueBubble *dialogue_get(int index)
{
    if (index < 0 || index >= g_count)
        return NULL;
    return &g_bubbles[index];
}

void dialogue_render(void)
{
    if (!g_count || !window_get_framebuffer())
        return;
    GameState *gs = game_get_state();
    for (int i = 0; i < g_count; i++) {
        const DialogueBubble *b = &g_bubbles[i];
        int sx = 0, sy = 0;
        if (gs && b->speaker >= 0 && b->speaker < gs->participant_count) {
            const Participant *p = &gs->participants[b->speaker];
            house_view_project(p->x, p->y, &sx, &sy);
        } else {
            continue;
        }
        int width = font_measure_text(b->text) + 12;
        int height = 17;
        int x = sx - width / 2;
        int y = sy - 64;
        if (x < 2) x = 2;
        if (x + width > WINDOW_WIDTH - 2) x = WINDOW_WIDTH - 2 - width;
        if (y < HOUSE_SCENE_TOP + 2) y = HOUSE_SCENE_TOP + 2;
        if (y + height > HOUSE_SCENE_BOTTOM - 2)
            y = HOUSE_SCENE_BOTTOM - 2 - height;
        /* Same panel/line/text colors used by the port HUD. */
        window_draw_rect(x, y, width, height, 0x0868);
        window_draw_rect(x, y, width, 2, 0xff6a);
        font_draw_text(b->text, x + 6, y + 4, 0xffff, 1);
    }
}
