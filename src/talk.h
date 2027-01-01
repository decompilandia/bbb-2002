/* BBB 2002 TALK + STRINGS sections from BBB.DAT.
 *
 * Evidence (all offsets relative to extracted/BBB.DAT):
 *   [STRINGS] at 0x16d6399, size 0x266f. Loaded by StrCtrl_LoadFromFile
 *   (0x0042b0c0): header (count, slots, data_size), count 12-byte records
 *   (id, offset, length), then the text blob.
 *   [TALK] at 0x16da81f, size 0x188. Loaded by FUN_004213a0:
 *   +0x00 u32 total_frames = 236, +0x04 u32 group_count = 24, then
 *   group_count records of 16 bytes:
 *     { u32 aux0, u32 aux1, u32 first_frame, u32 frame_count }
 *   The loader builds the inverse frame->group map. FUN_004215e0 picks a
 *   random group in [12, group_count) and FUN_004214c0 picks a frame inside
 *   that group (param_2 == -1 means random frame).
 */
#ifndef BBB_TALK_H
#define BBB_TALK_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t aux0;
    uint32_t aux1;
    uint32_t first_frame;
    uint32_t frame_count;
} TalkGroup;

bool talk_init(void);
void talk_shutdown(void);
bool talk_loaded(void);

int talk_frame_total(void);
int talk_group_count(void);
bool talk_get_group(int index, TalkGroup *out);
int talk_group_start(int index);
int talk_group_frames(int index);
/* Inverse lookup built by FUN_004213a0, or -1 outside the table. */
int talk_group_of_frame(int frame);

/* FUN_004215e0: random group in [12, group_count), -1 if unavailable. */
int talk_pick_group(void);
/* FUN_004214c0 with param_2 == -1: frame inside group avoiding repeat. */
int talk_select_frame(int group);
/* FUN_004214c0 with an explicit offset inside the group. */
int talk_select_frame_at(int group, int frame_offset);

/* Original STRINGS text by ID, UTF-8 (CP1252/Latin-1 converted). */
const char *talk_string(int string_id);
int talk_string_count(void);

#endif /* BBB_TALK_H */
