#include "audio_events.h"
#include "audio_mixer.h"
#include "dat.h"
#include "sdl_dyn.h"
#include <stdio.h>
#include <string.h>

static AudioBank sound_bank, music_bank;
static AudioMixer mixer;
static bool initialized, enabled = true;
static int volume = 128;

int audio_event_sound(int ev)
{
    switch (ev) {
    /* 00412420 (menu commands), 0040aa30 (house/UI commands). */
    case AUDIO_EV_CLICK: return 0x13;
    /* 00410530 enters public voting with 2 nominees, or all 3 finalists,
     * computes the public distribution, and plays 0x24 (state 0xe -> 0xf). */
    case AUDIO_EV_PAREDAO_FORMED: return 0x24;
    /* 00412a50: selecting a participant on the group ballot plays 0x17. */
    case AUDIO_EV_VOTE_CAST: return 0x17;
    /* 004117e0 clears eliminated participant's alive flag, then plays 0x23.
     * Also used for nomination/voting results at 00410ee0 / 004112b0.
     * No separate winner fanfare is proven: WINNER stays unmapped. */
    case AUDIO_EV_ELIMINATION: return 0x23;
    default: return -1;
    }
}

static bool load_bank(AudioBank *bank, bool music)
{
    const char *name = music ? "BBBMUSIC.DAT" : "BBBSOUND.DAT";
    const char *primary = dat_get_path(DAT_TYPE_PRIMARY);
    char path[4096];
    /* Resolve next to the active primary DAT, including absolute paths when
     * launched from another working directory. Do not reinitialize dat.c. */
    if (primary) {
        const char *slash = strrchr(primary, '/');
        if (slash) {
            size_t prefix = (size_t)(slash - primary) + 1;
            if (prefix + strlen(name) < sizeof path) {
                memcpy(path, primary, prefix);
                strcpy(path + prefix, name);
                if (audio_bank_load(bank, path, music)) return true;
            }
        }
    }
    const char *dirs[] = {"", "data/", "extracted/"};
    for (unsigned i = 0; i < sizeof dirs / sizeof dirs[0]; ++i) {
        snprintf(path, sizeof path, "%s%s", dirs[i], name);
        if (audio_bank_load(bank, path, music)) return true;
    }
    return false;
}

static void callback(void *userdata, uint8_t *output, int bytes)
{
    if (bytes > 0) audio_mixer_render(userdata, output, (size_t)bytes);
}

bool audio_events_init(void)
{
    if (initialized) return true;
    if (!load_bank(&sound_bank, false) || !load_bank(&music_bank, true)) {
        fprintf(stderr, "[AUDIO] BBBSOUND/BBBMUSIC ausente ou invalido; audio desativado\n");
        goto fail;
    }
    audio_mixer_init(&mixer, &sound_bank, &music_bank);
    mixer.volume = volume;
    mixer.enabled = enabled;
    if (!sdl_dyn_audio_open(callback, &mixer)) {
        { const char *err37 = sdl_dyn_audio_error();
          fprintf(stderr, "[AUDIO] %s; audio desativado\n", err37 ? err37 : "erro de audio"); }
        goto fail;
    }
    initialized = true;
    fprintf(stderr, "[AUDIO] %u efeitos, %u musicas: PCM S16LE mono 22050 Hz (SDL2)\n",
            sound_bank.count, music_bank.count);
    sdl_dyn_audio_pause(false);
    return true;
fail:
    audio_bank_free(&sound_bank);
    audio_bank_free(&music_bank);
    memset(&mixer, 0, sizeof mixer);
    return false;
}

/* Existing main calls sound_init even with BBB_SDL_STUB, while its explicit
 * audio_events_init is compiled out there. The compatibility aliases in the
 * header route that entry point here without editing another front's files.
 * Audio failure is nonfatal for the game, but init itself reports failure. */
bool audio_events_start(void)
{
    (void)audio_events_init();
    return true;
}

bool audio_events_available(void) { return initialized; }

void audio_events_shutdown(void)
{
    if (!initialized) return;
    sdl_dyn_audio_close();
    initialized = false;
    audio_bank_free(&sound_bank);
    audio_bank_free(&music_bank);
    memset(&mixer, 0, sizeof mixer);
}

void audio_event(int ev)
{
    int id = audio_event_sound(ev);
    if (!initialized || id < 0 || (unsigned)id >= sound_bank.count) return;
    sdl_dyn_audio_lock();
    (void)audio_mixer_effect(&mixer, (unsigned)id);
    sdl_dyn_audio_unlock();
}

void audio_events_set_volume(int value)
{
    if (value < 0) value = 0;
    if (value > 128) value = 128;
    volume = value;
    if (!initialized) return;
    sdl_dyn_audio_lock();
    mixer.volume = value;
    sdl_dyn_audio_unlock();
}

void audio_events_set_enabled(bool value)
{
    enabled = value;
    if (!initialized) return;
    sdl_dyn_audio_lock();
    mixer.enabled = value;
    /* Discard effects when disabled; music resumes at its current position. */
    if (!value) memset(mixer.voices, 0, sizeof mixer.voices);
    sdl_dyn_audio_unlock();
}
