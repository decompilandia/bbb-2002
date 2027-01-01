#ifndef BBB_DIARY_H
#define BBB_DIARY_H

#include <stdbool.h>
#include <stddef.h>

/* Inferencia registrada em PARIDADE.md: nao ha secao de diario no DAT
 * nem constante correspondente no decomp; valores do buffer atual. */
#define DIARY_CAPACITY 128
#define DIARY_TEXT_MAX 160
/* Horas derivadas do relogio original (daycycle: (tempo/10+6)%24) e do
 * formato original STRING 464 "Tempo Restante: %02d:%02d". */
#define DIARY_HOUR_MIN 0
#define DIARY_HOUR_MAX 23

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
const DiaryEntry *diary_find_last(int participant_id, int day);
bool diary_dump(const char *path);

#endif /* BBB_DIARY_H */
