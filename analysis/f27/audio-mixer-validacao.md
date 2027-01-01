# frente 27 - audio-mixer-validacao (beam)

TAREFA: auditar audio_mixer: canal invalido, volume/pan fora de faixa, buffer curto.

---

## Bugs concretos encontrados

| bug | cenario | correcao minima |
|---|---|---|
| `sound->voices` maior que `AUDIO_BANK_MAX` | banco corrompido/invalido; loop escreve fora de `voices[AUDIO_BANK_MAX]` | validar/clampar `voices` a `AUDIO_BANK_MAX` em `effect` e `render` |
| `voice->id >= sound->count` em voz ativa | estado corrompido; `clips[voice->id]` fora do buffer | validar `voice->id` e desativar a voz |
| `mix->track >= music->count` | estado corrompido; `clips[track]` fora do buffer | resetar `track = 0` |
| `pos + 2 > clip->size` | sample curto/clip impar; leitura de 2 bytes fora do clip | checar tamanho antes de ler e resetar/desativar |
| `output == NULL` ou `bytes < 2` | buffer curto/NULL; `memset`/render invalidos | checar antes de `memset` e retornar se invalido |
| `mix == NULL` em `init`/`render` | entrada invalida | retornar cedo |

Volume ja e clamped em `0..128`; nao existe pan neste mixer; nao ha NaN/infinito no caminho atual porque o loop de ganho comeca em `p=1`.

## Correcao minima para colar

```c
/* src/audio_mixer.c */
void audio_mixer_init(AudioMixer *mix, const AudioBank *sound, const AudioBank *music)
{
    if (!mix) return;
    memset(mix, 0, sizeof *mix);
    mix->sound = sound;
    mix->music = music;
    mix->volume = 128;
    mix->enabled = true;
    for (unsigned p = 1; p <= 100; ++p) {
        int ds = (int)(-1000.0 * log2(100.0 / p));
        mix->gain[p] = (uint32_t)(pow(10.0, ds / 2000.0) * 16777216.0);
    }
}

bool audio_mixer_effect(AudioMixer *mix, unsigned id)
{
    if (!mix || !mix->enabled || !mix->sound || id >= mix->sound->count) return false;
    if (mix->sound->voices > AUDIO_BANK_MAX) return false;

    const AudioClip *clip = &mix->sound->clips[id];
    unsigned same = 0, active = 0;
    int slot = -1, victim = -1;

    for (uint32_t i = 0; i < mix->sound->voices; ++i) {
        AudioVoice *voice = &mix->voices[i];
        if (!voice->active) {
            if (slot < 0) slot = (int)i;
            continue;
        }
        if (voice->id >= mix->sound->count) {
            voice->active = false;
            voice->pos = 0;
            continue;
        }
        ++active;
        const AudioClip *other = &mix->sound->clips[voice->id];
        if (clip->group && clip->group == other->group) return false;
        if (voice->id == id) {
            ++same;
            if ((mix->frames - voice->started) * 10000000 <
                (uint64_t)mix->sound->retrigger_ticks * mix->sound->rate) return false;
        }
        if (other->priority < clip->priority &&
            (victim < 0 || other->priority < mix->sound->clips[mix->voices[victim].id].priority ||
             (other->priority == mix->sound->clips[mix->voices[victim].id].priority &&
              voice->started < mix->voices[victim].started))) victim = (int)i;
    }

    if (same >= clip->max_instances) return false;
    if (active >= mix->sound->voice_limit) slot = victim;
    if (slot < 0) return false;
    mix->voices[slot] = (AudioVoice){.id = id, .started = mix->frames, .active = true};
    return true;
}

static int sample(const AudioBank *bank, const AudioClip *clip, uint32_t pos)
{
    if (!bank || !clip || !bank->bytes || (uint64_t)pos + 2 > clip->size) return 0;
    const uint8_t *p = bank->bytes + clip->offset + pos;
    unsigned n = p[0] | (unsigned)p[1] << 8;
    return n < 0x8000 ? (int)n : (int)n - 0x10000;
}

void audio_mixer_render(AudioMixer *mix, uint8_t *output, size_t bytes)
{
    if (output && bytes) memset(output, 0, bytes);
    if (!mix || !mix->enabled || !output || bytes < 2) return;

    int master = mix->volume < 0 ? 0 : mix->volume > 128 ? 128 : mix->volume;
    unsigned percent = (unsigned)master * 100u / 128u;
    if (percent > 100) percent = 100;
    uint32_t effect_gain = mix->gain[percent];
    uint32_t music_gain = mix->gain[percent * 75 / 100];

    unsigned voices = 0;
    if (mix->sound) {
        voices = mix->sound->voices;
        if (voices > AUDIO_BANK_MAX) voices = AUDIO_BANK_MAX;
    }

    for (size_t j = 0; j + 1 < bytes; j += 2) {
        ++mix->frames;
        int64_t music = 0;
        int effects = 0;

        if (mix->music && mix->music->count) {
            if (mix->track >= mix->music->count) mix->track = 0;
            const AudioClip *clip = &mix->music->clips[mix->track];
            if (clip->size >= 2 && (uint64_t)mix->music_pos + 2 <= clip->size) {
                music = (int64_t)sample(mix->music, clip, mix->music_pos) * music_gain;
                mix->music_pos += 2;
                if ((uint64_t)mix->music_pos + 2 > clip->size) {
                    mix->music_pos = 0;
                    mix->track = mix->track == 0 && mix->music->count > 1 ? 1 : 0;
                }
            } else {
                mix->music_pos = 0;
            }
        }

        if (mix->sound) for (unsigned i = 0; i < voices; ++i) {
            AudioVoice *voice = &mix->voices[i];
            if (!voice->active) continue;
            if (voice->id >= mix->sound->count) {
                voice->active = false;
                voice->pos = 0;
                continue;
            }
            const AudioClip *clip = &mix->sound->clips[voice->id];
            if (clip->size < 2) {
                voice->active = false;
                voice->pos = 0;
                continue;
            }
            if ((uint64_t)voice->pos + 2 <= clip->size) {
                effects += sample(mix->sound, clip, voice->pos);
                voice->pos += 2;
                if ((uint64_t)voice->pos + 2 > clip->size) {
                    voice->pos = 0;
                    voice->active = clip->loop;
                }
            } else {
                voice->pos = 0;
                voice->active = clip->loop;
            }
        }

        int sum = (int)((music + (int64_t)effects * effect_gain) / 16777216);
        if (sum > 32767) sum = 32767;
        if (sum < -32768) sum = -32768;
        unsigned n = (unsigned)sum & 0xffff;
        output[j] = (uint8_t)n;
        output[j + 1] = (uint8_t)(n >> 8);
    }
}
```

## Selftest headless

Adicionar em `audio_mixer.h`:

```c
bool audio_mixer_selftest(void);
```

Implementacao:

```c
#include <stdlib.h>

bool audio_mixer_selftest(void)
{
    static const uint8_t pcm[8] = { 0x34, 0x12, 0x78, 0x56, 0, 0, 0, 0 };
    AudioBank *sound = calloc(1, sizeof(AudioBank) + sizeof(AudioClip));
    if (!sound) return false;
    sound->bytes = pcm;
    sound->count = 1;
    sound->voices = 1;
    sound->voice_limit = 1;
    sound->rate = 22050;
    sound->retrigger_ticks = 0;
    sound->clips[0].offset = 0;
    sound->clips[0].size = 4;
    sound->clips[0].priority = 0;
    sound->clips[0].group = 0;
    sound->clips[0].max_instances = 1;
    sound->clips[0].loop = false;

    AudioMixer mix;
    audio_mixer_init(&mix, sound, NULL);

    if (audio_mixer_effect(&mix, 999)) { free(sound); return false; }

    mix.voices[0].active = true;
    mix.voices[0].id = 999;
    mix.voices[0].pos = 10;
    uint8_t out[4] = { 1, 2, 3, 4 };
    audio_mixer_render(&mix, out, sizeof out);
    if (mix.voices[0].active) { free(sound); return false; }

    sound->clips[0].size = 1;
    mix.voices[0] = (AudioVoice){ .id = 0, .started = mix.frames, .active = true, .pos = 0 };
    uint8_t out2[2];
    audio_mixer_render(&mix, out2, 2);
    if (mix.voices[0].active) { free(sound); return false; }

    sound->voices = AUDIO_BANK_MAX + 1;
    if (audio_mixer_effect(&mix, 0)) { free(sound); return false; }
    sound->voices = 1;
    sound->clips[0].size = 4;

    mix.volume = 1000;
    audio_mixer_render(&mix, out2, 2);

    audio_mixer_render(NULL, out2, 2);
    audio_mixer_render(&mix, NULL, 2);
    audio_mixer_render(&mix, out2, 1);

    AudioBank *music = calloc(1, sizeof(AudioBank) + sizeof(AudioClip));
    if (music) {
        music->bytes = pcm;
        music->count = 1;
        music->clips[0].offset = 0;
        music->clips[0].size = 4;
        mix.music = music;
        mix.track = 5;
        audio_mixer_render(&mix, out2, 2);
        if (mix.track != 0) { free(sound); free(music); return false; }
        free(music);
    }

    free(sound);
    return true;
}
```

Registrar no `--selftest`:

```c
if (!audio_mixer_selftest()) return 1;
```
