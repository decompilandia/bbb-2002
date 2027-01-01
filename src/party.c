#include "party.h"
#include "game.h"
#include <string.h>

#define MAX_GUESTS 16

static bool s_initialized = false;
static bool s_active = false;
static int s_day = -1;
static int s_theme = -1;
static int s_guests[MAX_GUESTS];
static int s_guest_count = 0;

/* Nenhuma string de tema de festa existe na tabela original.
 * Os nomes antigos eram invencao e foram removidos pela frente 3. */

bool party_init(void) {
    if (s_initialized) {
        return true;
    }
    s_active = false;
    s_day = -1;
    s_theme = -1;
    s_guest_count = 0;
    memset(s_guests, 0, sizeof(s_guests));
    s_initialized = true;
    return true;
}

void party_shutdown(void) {
    if (!s_initialized) {
        return;
    }
    s_active = false;
    s_day = -1;
    s_theme = -1;
    s_guest_count = 0;
    memset(s_guests, 0, sizeof(s_guests));
    s_initialized = false;
}

bool party_start(int day, int theme) {
    if (!s_initialized) {
        return false;
    }
    if (theme < 0) {
        return false;
    }
    if (day < 0) {
        return false;
    }
    s_active = true;
    s_day = day;
    s_theme = theme;
    s_guest_count = 0;
    memset(s_guests, 0, sizeof(s_guests));
    return true;
}

void party_end(void) {
    if (!s_initialized || !s_active) {
        return;
    }
    /* Frente 20: encerrar limpa convidados/dia/tema; sem isso
     * party_guest_count/has_guest vazavam a festa anterior. */
    s_active = false;
    s_day = -1;
    s_theme = -1;
    s_guest_count = 0;
    memset(s_guests, 0, sizeof(s_guests));
}

bool party_is_active(void) {
    return s_initialized && s_active;
}

int party_get_day(void) {
    if (!s_initialized || !s_active) {
        return -1;
    }
    return s_day;
}

int party_get_theme(void) {
    if (!s_initialized || !s_active) {
        return -1;
    }
    return s_theme;
}

const char *party_theme_name(int theme) {
    /* Analise fidelidade-festa: zero strings de festa/tema no original. */
    (void)theme;
    return NULL;
}

bool party_add_guest(int participant_id) {
    if (!s_initialized || !s_active) {
        return false;
    }
    /* Frente 24: convidado fora dos slots nao existe. */
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }
    if (s_guest_count >= MAX_GUESTS) {
        return false;
    }
    for (int i = 0; i < s_guest_count; ++i) {
        if (s_guests[i] == participant_id) {
            return false;
        }
    }
    s_guests[s_guest_count] = participant_id;
    s_guest_count++;
    return true;
}

int party_guest_count(void) {
    if (!s_initialized || !s_active) {
        return 0;
    }
    return s_guest_count;
}

bool party_has_guest(int participant_id) {
    if (!s_initialized || !s_active || participant_id < 0 ||
        participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }
    for (int i = 0; i < s_guest_count; ++i) {
        if (s_guests[i] == participant_id) {
            return true;
        }
    }
    return false;
}

float party_fun_bonus(int participant_id) {
    if (!s_initialized || !s_active) {
        return 0.0f;
    }
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return 0.0f;
    }
    for (int i = 0; i < s_guest_count; ++i) {
        if (s_guests[i] == participant_id) {
            return 1.0f;
        }
    }
    return 0.0f;
}
