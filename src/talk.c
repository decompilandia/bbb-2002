#include "talk.h"
#include "dat.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TALK_MAX_GROUPS 64
#define TALK_MAX_FRAMES 100000
#define TALK_MAX_STRINGS 4096

static bool g_loaded;
static uint32_t g_frame_total;
static uint32_t g_group_count;
static TalkGroup g_groups[TALK_MAX_GROUPS];
static int g_frame_group[TALK_MAX_FRAMES];
static int g_last_frame[TALK_MAX_GROUPS];

static char *g_strings[TALK_MAX_STRINGS];
static int g_string_count;

static uint8_t *read_section(const char *tag, uint32_t *out_size)
{
    uint32_t offset = 0, size = 0;
    if (!dat_find_section(DAT_TYPE_PRIMARY, tag, &offset, &size) || !size)
        return NULL;
    uint8_t *buf = malloc(size);
    if (!buf)
        return NULL;
    if (dat_read(DAT_TYPE_PRIMARY, offset, buf, size) != size) {
        free(buf);
        return NULL;
    }
    if (out_size)
        *out_size = size;
    return buf;
}

static uint32_t le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* Convert the raw StrCtrl blob bytes to UTF-8. The original stores CP1252/
 * Latin-1 single-byte text; 0x81 is the one undefined CP1252 slot and is
 * emitted as U+FFFD like the extracted strings table. */
static char *to_utf8(const uint8_t *src, uint32_t len)
{
    size_t out_cap = (size_t)len * 3 + 1;
    char *out = malloc(out_cap);
    if (!out)
        return NULL;
    size_t n = 0;
    for (uint32_t i = 0; i < len && src[i]; i++) {
        uint8_t c = src[i];
        if (c < 0x80) {
            out[n++] = (char)c;
        } else if (c == 0x81) {
            out[n++] = (char)0xef;
            out[n++] = (char)0xbf;
            out[n++] = (char)0xbd;
        } else {
            uint32_t cp = c;
            if (c >= 0x80 && c <= 0x9f) {
                static const uint16_t cp1252[32] = {
                    0x20ac, 0xfffd, 0x201a, 0x0192, 0x201e, 0x2026, 0x2020, 0x2021,
                    0x02c6, 0x2030, 0x0160, 0x2039, 0x0152, 0xfffd, 0x017d, 0xfffd,
                    0xfffd, 0x2018, 0x2019, 0x201c, 0x201d, 0x2022, 0x2013, 0x2014,
                    0x02dc, 0x2122, 0x0161, 0x203a, 0x0153, 0xfffd, 0x017e, 0x0178
                };
                cp = cp1252[c - 0x80];
            }
            if (cp < 0x800) {
                out[n++] = (char)(0xc0 | (cp >> 6));
                out[n++] = (char)(0x80 | (cp & 0x3f));
            } else {
                out[n++] = (char)(0xe0 | (cp >> 12));
                out[n++] = (char)(0x80 | ((cp >> 6) & 0x3f));
                out[n++] = (char)(0x80 | (cp & 0x3f));
            }
        }
    }
    out[n] = '\0';
    return out;
}

static bool load_strings(void)
{
    uint32_t size = 0;
    uint8_t *buf = read_section("[STRINGS]", &size);
    if (!buf)
        return false;
    if (size < 12) {
        free(buf);
        return false;
    }
    uint32_t count = le32(buf);
    uint32_t slots = le32(buf + 4);
    uint32_t blob_size = le32(buf + 8);
    if (count > TALK_MAX_STRINGS || slots > TALK_MAX_STRINGS ||
        (uint64_t)12 + (uint64_t)count * 12 + blob_size > size) {
        free(buf);
        return false;
    }
    const uint8_t *blob = buf + 12 + (size_t)count * 12;
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t *rec = buf + 12 + (size_t)i * 12;
        uint32_t id = le32(rec);
        uint32_t off = le32(rec + 4);
        uint32_t len = le32(rec + 8);
        if (id >= TALK_MAX_STRINGS || (uint64_t)off + len > blob_size)
            continue;
        if (!g_strings[id]) {
            g_strings[id] = to_utf8(blob + off, len);
            if (g_strings[id])
                g_string_count++;
        }
    }
    free(buf);
    return true;
}

static bool load_talk(void)
{
    uint32_t size = 0;
    uint8_t *buf = read_section("[TALK]", &size);
    if (!buf)
        return false;
    if (size < 8) {
        free(buf);
        return false;
    }
    uint32_t frames = le32(buf);
    uint32_t groups = le32(buf + 4);
    if (!frames || frames > TALK_MAX_FRAMES || !groups ||
        groups > TALK_MAX_GROUPS || 8 + (uint64_t)groups * 16 > size) {
        free(buf);
        return false;
    }
    memset(g_groups, 0, sizeof(g_groups));
    for (uint32_t i = 0; i < frames; i++)
        g_frame_group[i] = -1;
    for (uint32_t i = 0; i < groups; i++) {
        const uint8_t *rec = buf + 8 + (size_t)i * 16;
        g_groups[i].aux0 = le32(rec);
        g_groups[i].aux1 = le32(rec + 4);
        g_groups[i].first_frame = le32(rec + 8);
        g_groups[i].frame_count = le32(rec + 12);
        uint64_t end = (uint64_t)g_groups[i].first_frame + g_groups[i].frame_count;
        if (end > frames) {
            free(buf);
            return false;
        }
        /* Same inverse table as FUN_004213a0. */
        for (uint32_t j = 0; j < g_groups[i].frame_count; j++)
            g_frame_group[g_groups[i].first_frame + j] = (int)i;
    }
    g_frame_total = frames;
    g_group_count = groups;
    free(buf);
    return true;
}

bool talk_init(void)
{
    talk_shutdown();
    if (!load_strings()) {
        talk_shutdown();
        return false;
    }
    if (!load_talk()) {
        talk_shutdown();
        return false;
    }
    for (uint32_t i = 0; i < TALK_MAX_GROUPS; i++)
        g_last_frame[i] = -1;
    g_loaded = true;
    return true;
}

void talk_shutdown(void)
{
    for (int i = 0; i < TALK_MAX_STRINGS; i++) {
        free(g_strings[i]);
        g_strings[i] = NULL;
    }
    g_string_count = 0;
    g_frame_total = 0;
    g_group_count = 0;
    memset(g_frame_group, 0, sizeof(g_frame_group));
    memset(g_groups, 0, sizeof(g_groups));
    g_loaded = false;
}

bool talk_loaded(void) { return g_loaded; }
int talk_frame_total(void) { return (int)g_frame_total; }
int talk_group_count(void) { return (int)g_group_count; }
int talk_string_count(void) { return g_string_count; }

bool talk_get_group(int index, TalkGroup *out)
{
    if (index < 0 || (uint32_t)index >= g_group_count || !out)
        return false;
    *out = g_groups[index];
    return true;
}

int talk_group_start(int index)
{
    if (index < 0 || (uint32_t)index >= g_group_count)
        return -1;
    return (int)g_groups[index].first_frame;
}

int talk_group_frames(int index)
{
    if (index < 0 || (uint32_t)index >= g_group_count)
        return -1;
    return (int)g_groups[index].frame_count;
}

int talk_group_of_frame(int frame)
{
    if (frame < 0 || (uint32_t)frame >= g_frame_total)
        return -1;
    return g_frame_group[frame];
}

int talk_pick_group(void)
{
    if (!g_group_count)
        return -1;
    /* FUN_004215e0: random in [12, group_count), avoiding recent reuse. */
    uint32_t base = g_group_count > 12 ? 12u : 0u;
    uint32_t span = g_group_count - base;
    if (!span)
        return -1;
    return (int)(base + (uint32_t)rand() % span);
}

int talk_select_frame_at(int group, int frame_offset)
{
    if (group < 0 || (uint32_t)group >= g_group_count || frame_offset < 0)
        return -1;
    const TalkGroup *g = &g_groups[group];
    if (!g->frame_count)
        return -1;
    uint32_t off = (uint32_t)frame_offset % g->frame_count;
    g_last_frame[group] = (int)(g->first_frame + off);
    return g_last_frame[group];
}

int talk_select_frame(int group)
{
    if (group < 0 || (uint32_t)group >= g_group_count)
        return -1;
    const TalkGroup *g = &g_groups[group];
    if (!g->frame_count)
        return -1;
    /* FUN_004214c0, param_2 == -1: random frame inside the group, retrying
     * the next offset when the frame was the last one used. */
    uint32_t off = (uint32_t)rand() % g->frame_count;
    int chosen = (int)(g->first_frame + off);
    if (g->frame_count > 1 && chosen == g_last_frame[group]) {
        off = (off + 1) % g->frame_count;
        chosen = (int)(g->first_frame + off);
    }
    g_last_frame[group] = chosen;
    return chosen;
}

const char *talk_string(int string_id)
{
    if (string_id < 0 || string_id >= TALK_MAX_STRINGS)
        return NULL;
    return g_strings[string_id];
}
