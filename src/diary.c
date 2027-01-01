#include "diary.h"
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static DiaryEntry s_entries[DIARY_CAPACITY];
static int s_count = 0;
static int s_head = 0;
static bool s_initialized = false;

static int clamp_mood(int mood) {
    if (mood < -100) return -100;
    if (mood > 100) return 100;
    return mood;
}

static int logical_to_physical(int logical_index) {
    if (s_count < DIARY_CAPACITY) {
        return logical_index;
    }
    return (s_head + logical_index) % DIARY_CAPACITY;
}

bool diary_init(void) {
    if (s_initialized) {
        return true;
    }
    s_count = 0;
    s_head = 0;
    s_initialized = true;
    return true;
}

void diary_shutdown(void) {
    if (!s_initialized) {
        return;
    }
    s_count = 0;
    s_head = 0;
    s_initialized = false;
}

void diary_clear(void) {
    if (!s_initialized) {
        return;
    }
    s_count = 0;
    s_head = 0;
}

bool diary_add(int participant_id, int day, int hour, int mood, const char *text) {
    if (!s_initialized) {
        return false;
    }
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }
    if (day < 0) {
        return false;
    }
    if (hour < DIARY_HOUR_MIN || hour > DIARY_HOUR_MAX) {
        return false;
    }
    if (text == NULL || text[0] == '\0') {
        return false;
    }

    int phys_idx;
    if (s_count < DIARY_CAPACITY) {
        phys_idx = s_count;
        s_count++;
    } else {
        phys_idx = s_head;
        s_head = (s_head + 1) % DIARY_CAPACITY;
    }

    DiaryEntry *entry = &s_entries[phys_idx];
    entry->participant_id = participant_id;
    entry->day = day;
    entry->hour = hour;
    entry->mood = clamp_mood(mood);
    strncpy(entry->text, text, DIARY_TEXT_MAX - 1);
    entry->text[DIARY_TEXT_MAX - 1] = '\0';

    return true;
}

int diary_count(void) {
    if (!s_initialized) {
        return 0;
    }
    return s_count;
}

int diary_count_for(int participant_id) {
    if (!s_initialized || participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < s_count; i++) {
        int phys = logical_to_physical(i);
        if (s_entries[phys].participant_id == participant_id) {
            count++;
        }
    }
    return count;
}

const DiaryEntry *diary_get(int index) {
    if (!s_initialized || index < 0 || index >= s_count) {
        return NULL;
    }
    int phys = logical_to_physical(index);
    return &s_entries[phys];
}

const DiaryEntry *diary_last_for(int participant_id) {
    if (!s_initialized || participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS || s_count == 0) {
        return NULL;
    }
    for (int i = s_count - 1; i >= 0; i--) {
        int phys = logical_to_physical(i);
        if (s_entries[phys].participant_id == participant_id) {
            return &s_entries[phys];
        }
    }
    return NULL;
}

const DiaryEntry *diary_find_last(int participant_id, int day) {
    if (!s_initialized || participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS || day < 0) {
        return NULL;
    }
    for (int i = s_count - 1; i >= 0; i--) {
        int phys = logical_to_physical(i);
        const DiaryEntry *e = &s_entries[phys];
        if (e->participant_id == participant_id && e->day == day) {
            return e;
        }
    }
    return NULL;
}

bool diary_dump(const char *path) {
    if (!s_initialized || path == NULL) {
        return false;
    }
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        return false;
    }
    for (int i = 0; i < s_count; i++) {
        int phys = logical_to_physical(i);
        const DiaryEntry *e = &s_entries[phys];
        fprintf(f, "%d %d %d %d %s\n", e->day, e->hour, e->participant_id, e->mood, e->text);
    }
    fclose(f);
    return true;
}
