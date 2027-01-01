/* Speech bubbles for original social actions (STRINGS 380..392 and the
 * YES/NO replies 335/336). No text is authored here: every bubble copies a
 * string loaded from the BBB.DAT [STRINGS] section by src/talk.c. The talk
 * group/frame pair comes from the original [TALK] table. */
#ifndef BBB_DIALOGUE_H
#define BBB_DIALOGUE_H

#include <stdbool.h>

#define DIALOGUE_MAX_BUBBLES 16
#define DIALOGUE_DEFAULT_SECONDS 3.0f

typedef struct {
    int speaker;      /* participant id (or slot) that emits the bubble */
    int target;       /* participant id for replies, -1 otherwise */
    int action;       /* original action string id 380..392, or -1 */
    int string_id;    /* original STRINGS id shown in the bubble */
    int group;        /* TALK group selected for this bubble */
    int frame;        /* TALK frame selected inside the group */
    float remaining;  /* seconds until expiry (presentation timer) */
    char text[128];   /* UTF-8 copy of talk_string(string_id) */
} DialogueBubble;

bool dialogue_init(void);
void dialogue_shutdown(void);
void dialogue_clear(void);

/* Show one original string in a bubble attached to speaker. */
bool dialogue_say(int speaker, int string_id, float seconds);
/* Social interaction: speaker shows the original action name (380..392);
 * target answers with original "Sim" (335) or "Não" (336). */
bool dialogue_interact(int speaker, int target, int action, bool accepted);

void dialogue_update(float dt);
int dialogue_count(void);
const DialogueBubble *dialogue_get(int index);

/* Draw all active bubbles over the framebuffer (needs font/window/house). */
void dialogue_render(void);

#endif /* BBB_DIALOGUE_H */
