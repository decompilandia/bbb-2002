#include "bigfone.h"
#include "game.h"

#include <limits.h>

/* Analise fidelidade-bigfone: nenhuma string de Big Fone no original.
 * As mensagens antigas eram invencao e foram removidas pela frente 3. */

static bool g_ringing = false;
static int g_current_message = -1;
static int g_last_answerer = -1;
static int g_ring_count = 0;
static int g_ring_day = 0;
static int g_ring_hour = 0;

static int bigfone_message_total(void)
{
    return 0;
}

bool bigfone_init(void)
{
    bigfone_clear();
    return true;
}

void bigfone_shutdown(void)
{
    bigfone_clear();
}

void bigfone_clear(void)
{
    g_ringing = false;
    g_current_message = -1;
    g_last_answerer = -1;
    g_ring_count = 0;
    g_ring_day = 0;
    g_ring_hour = 0;
}

bool bigfone_ring(int day, int hour, int message_id)
{
    if (g_ringing) {
        return false;
    }
    if (message_id < 0 || day < 0 || hour < 0 || hour > 23 ||
        g_ring_count == INT_MAX) {
        return false;
    }

    g_ringing = true;
    g_current_message = message_id;
    g_ring_day = day;
    g_ring_hour = hour;
    g_ring_count++;
    return true;
}

bool bigfone_is_ringing(void)
{
    return g_ringing;
}

int bigfone_answer(int participant_id)
{
    int message_id;

    if (!g_ringing || participant_id < 0 ||
        participant_id >= GAME_MAX_PARTICIPANTS) {
        return -1;
    }

    message_id = g_current_message;
    g_last_answerer = participant_id;
    g_ringing = false;
    g_current_message = -1;
    return message_id;
}

int bigfone_last_answerer(void)
{
    return g_last_answerer;
}

int bigfone_ring_count(void)
{
    return g_ring_count;
}

int bigfone_message_count(void)
{
    return bigfone_message_total();
}

const char *bigfone_message_text(int message_id)
{
    /* Analise fidelidade-bigfone: nao existe texto original de Big Fone. */
    (void)message_id;
    return NULL;
}
