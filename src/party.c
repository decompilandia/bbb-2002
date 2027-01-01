#include "party.h"
#include <string.h>

#define MAX_GUESTS 16

static bool s_initialized = false;
static bool s_active = false;
static int s_day = -1;
static int s_theme = -1;
static int s_guests[MAX_GUESTS];
static int s_guest_count = 0;

static const char *s_theme_names[4] = {
    "Anos 80",
    "Havaiana",
    "Fantasia",
    "Sertanejo"
};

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
    if (theme < 0 || theme > 3) {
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
    s_active = false;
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
    if (theme < 0 || theme > 3) {
        return NULL;
    }
    return s_theme_names[theme];
}

bool party_add_guest(int participant_id) {
    if (!s_initialized || !s_active) {
        return false;
    }
    if (participant_id < 0) {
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
    if (!s_initialized) {
        return 0;
    }
    return s_guest_count;
}

bool party_has_guest(int participant_id) {
    if (!s_initialized || participant_id < 0) {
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
    if (participant_id < 0) {
        return 0.0f;
    }
    for (int i = 0; i < s_guest_count; ++i) {
        if (s_guests[i] == participant_id) {
            return 1.0f;
        }
    }
    return 0.0f;
}
