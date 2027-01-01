#include "audio_dat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t le32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 |
           (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static bool range(size_t size, size_t off, size_t length)
{
    return off <= size && length <= size - off;
}

/* FUN_0042a170: uint32 count, then {char tag[32], uint32 offset}.
 * The supplied extracted files start at tag[0], omitting count=1. */
static bool section(const uint8_t *p, size_t size, const char *tag, size_t *offset)
{
    if (range(size, 0, 36) && memcmp(p, tag, 8) == 0) {
        uint32_t off = le32(p + 32);
        if (off < 40 || !range(size, off - 4, 0)) return false;
        *offset = off - 4;
        return true;
    }
    if (size < 4) return false;
    uint32_t count = le32(p);
    if (!count || count > 64 || !range(size, 4, (size_t)count * 36)) return false;
    for (uint32_t i = 0; i < count; ++i) {
        const uint8_t *r = p + 4 + i * 36;
        if (memcmp(r, tag, 8) == 0) {
            *offset = le32(r + 32);
            return *offset >= 4 + (size_t)count * 36 && *offset <= size;
        }
    }
    return false;
}

bool audio_bank_decode(AudioBank *bank, const void *bytes, size_t size, bool music)
{
    AudioBank b = {0};
    const uint8_t *p = bytes;
    size_t base, table, data;
    if (!bank || !p || size > 64u * 1024u * 1024u ||
        !section(p, size, music ? "[MUSIC]" : "[SOUND]", &base)) return false;
    b.rate = 22050;
    b.bits = 16;
    b.channels = 1;
    if (music) {
        /* Music_LoadBank 00403620: count and count * 8 relative offset/size
         * pairs. PCM format is set by 00403240 -> 004359a0(22050,16,1). */
        if (!range(size, base, 4)) return false;
        b.count = le32(p + base);
        if (!b.count || b.count > AUDIO_BANK_MAX ||
            !range(size, base + 4, (size_t)b.count * 8)) return false;
        table = base + 4;
        data = table + b.count * 8;
        b.end = data;
        for (uint32_t i = 0; i < b.count; ++i) {
            size_t off = le32(p + table + i * 8);
            uint32_t n = le32(p + table + i * 8 + 4);
            if (off > size - data || !n || (n & 1) ||
                !range(size, data + off, n)) return false;
            b.clips[i] = (AudioClip){.offset = (uint32_t)(data + off), .size = n};
            if (b.end < data + off + n) b.end = data + off + n;
        }
    } else {
        /* Sound.cpp loader 00434700 reads 0x124 bytes into this+0x80,
         * count * 40 records and pool_count * 100 buffer descriptors.
         * It overwrites record+30 with ftell, then reads record+14 bytes. */
        if (!range(size, base, 0x124)) return false;
        b.voice_limit = le32(p + base + 0x104);
        b.voices = le32(p + base + 0x108);
        uint32_t pools = le32(p + base + 0x10c);
        b.count = le32(p + base + 0x110);
        b.rate = le32(p + base + 0x114);
        b.bits = le32(p + base + 0x118);
        b.retrigger_ticks = le32(p + base + 0x11c);
        if (!b.voices || b.voices > AUDIO_BANK_MAX || pools > AUDIO_BANK_MAX ||
            !b.voice_limit || b.voice_limit > b.voices ||
            !b.count || b.count > AUDIO_BANK_MAX || b.rate != 22050 || b.bits != 16)
            return false;
        table = base + 0x124;
        if (!range(size, table, (size_t)b.count * 40 + (size_t)pools * 100))
            return false;
        data = table + b.count * 40 + pools * 100;
        for (uint32_t i = 0; i < b.count; ++i) {
            const uint8_t *r = p + table + i * 40;
            uint32_t n = le32(r + 14);
            uint32_t instances = le32(r + 10);
            if (!n || (n & 1) || !instances || instances > AUDIO_BANK_MAX ||
                !range(size, data, n)) return false;
            b.clips[i] = (AudioClip){.offset = (uint32_t)data, .size = n,
                .max_instances = instances, .group = le32(r + 34),
                .priority = r[38], .loop = r[39] != 0};
            data += n;
        }
        b.end = data;
    }
    b.bytes = malloc(size);
    if (!b.bytes) return false;
    memcpy(b.bytes, p, size);
    b.size = size;
    audio_bank_free(bank);
    *bank = b;
    return true;
}

bool audio_bank_load(AudioBank *bank, const char *path, bool music)
{
    if (!bank || !path) return false;
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    bool ok = false;
    uint8_t *bytes = NULL;
    if (fseek(f, 0, SEEK_END) != 0) goto done;
    long length = ftell(f);
    if (length <= 0 || length > 64L * 1024L * 1024L || fseek(f, 0, SEEK_SET) != 0)
        goto done;
    bytes = malloc((size_t)length);
    if (bytes && fread(bytes, 1, (size_t)length, f) == (size_t)length)
        ok = audio_bank_decode(bank, bytes, (size_t)length, music);
done:
    free(bytes);
    fclose(f);
    return ok;
}

void audio_bank_free(AudioBank *bank)
{
    if (!bank) return;
    free(bank->bytes);
    memset(bank, 0, sizeof *bank);
}

static void put32(uint8_t *p, uint32_t n)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = (uint8_t)(n >> (i * 8));
}

bool audio_bank_write_wav(const AudioBank *bank, unsigned id, const char *path)
{
    if (!bank || !bank->bytes || id >= bank->count || !path) return false;
    const AudioClip *clip = &bank->clips[id];
    uint8_t h[44] = {0};
    memcpy(h, "RIFF", 4); put32(h + 4, 36 + clip->size);
    memcpy(h + 8, "WAVEfmt ", 8); put32(h + 16, 16);
    h[20] = 1; h[22] = 1;
    put32(h + 24, bank->rate); put32(h + 28, bank->rate * 2);
    h[32] = 2; h[34] = 16;
    memcpy(h + 36, "data", 4); put32(h + 40, clip->size);
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    bool ok = fwrite(h, 1, sizeof h, f) == sizeof h &&
              fwrite(bank->bytes + clip->offset, 1, clip->size, f) == clip->size;
    if (fclose(f) != 0) ok = false;
    return ok;
}
