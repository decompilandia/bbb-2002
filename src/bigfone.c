#include "bigfone.h"

static const char *const BIGFONE_MESSAGES[] = {
    "Big Fone: va para o quarto branco.",
    "Big Fone: voce esta imune esta semana.",
    "Big Fone: escolha alguem para o paredao.",
    "Big Fone: a festa comeca agora."
};

static bool g_ringing = false;
static int g_current_message = -1;
static int g_last_answerer = -1;
static int g_ring_count = 0;
static int g_ring_day = 0;
static int g_ring_hour = 0;

static int bigfone_message_total(void)
{
    return (int)(sizeof(BIGFONE_MESSAGES) / sizeof(BIGFONE_MESSAGES[0]));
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
    if (message_id < 0 || message_id >= bigfone_message_total()) {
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

    if (!g_ringing || participant_id < 0) {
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
    if (message_id < 0 || message_id >= bigfone_message_total()) {
        return NULL;
    }
    return BIGFONE_MESSAGES[message_id];
}
