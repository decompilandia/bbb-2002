#ifndef BBB_DIARY_H
#define BBB_DIARY_H

#include <stdbool.h>
#include <stddef.h>

#define DIARY_CAPACITY 128
#define DIARY_TEXT_MAX 160

typedef struct {
    int participant_id;
    int day;
    int hour;
    int mood;
    char text[DIARY_TEXT_MAX];
} DiaryEntry;

bool diary_init(void);
void diary_shutdown(void);
void diary_clear(void);
bool diary_add(int participant_id, int day, int hour, int mood, const char *text);
int diary_count(void);
int diary_count_for(int participant_id);
const DiaryEntry *diary_get(int index);
const DiaryEntry *diary_last_for(int participant_id);
bool diary_dump(const char *path);

#endif /* BBB_DIARY_H */
