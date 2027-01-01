# frente 28 - sound-validacao2 (beam)

TAREFA: auditar sound (2a passagem): id de som invalido, volume fora de faixa, sem init, NULL.

---

| Bug | Cenario | Correcao minima em C (colar) |
|---|---|---|
| Init repetido vaza/reabre audio | `sound_init()` duas vezes sem `sound_shutdown()` | Guardar no inicio de `sound_init`: `if (g_sound.initialized) return true;` |
| Uso apos shutdown / estado nao zerado | chamadas apos `sound_shutdown()` ou duplo shutdown | Zerar estado no fim de `sound_shutdown`: `memset(&g_sound, 0, sizeof(g_sound));` e manter guards `if (!g_sound.initialized)` |
| id invalido em efeito | `id < 0` ou `id >= SOUND_EFFECT_MAX` | Usar `id < 0 \|\| id >= SOUND_EFFECT_MAX` em load/play |
| NULL/size invalido em `sound_load_effect` | `data == NULL` ou `size == 0` | `if (!data \|\| size == 0 \|\| size > (size_t)INT_MAX) return -1;` |
| Ponteiro solto apos falha de carga | `Mix_LoadWAV_RW` retorna NULL mas slot antigo ja foi liberado | Carregar em variavel temporaria; atribuir slot so em sucesso; em falha `g_sound.sounds[id] = NULL;` |
| Volume fora de faixa em play | `volume < 0` ou `volume > MIX_MAX_VOLUME` | `if (volume < 0 \|\| volume > MIX_MAX_VOLUME) return -1;` |
| Volume mestre fora de faixa | `sound_set_master_volume(-1/999)` | Clamp: `if (volume < 0) volume = 0; if (volume > MIX_MAX_VOLUME) volume = MIX_MAX_VOLUME;` |
| Path NULL/vazio em musica | `sound_load_music(NULL)` ou `""` | `if (!path \|\| !*path) return -1;` |

Trechos prontos para colar em `src/sound.c` (adicione `#include <limits.h>` no topo):

```c
bool sound_init(void)
{
    if (g_sound.initialized) {
        return true;
    }

    memset(&g_sound, 0, sizeof(g_sound));

    if (Mix_OpenAudio(SOUND_FREQUENCY, AUDIO_S16SYS,
                      SOUND_CHANNELS, SOUND_CHUNK_SIZE) != 0) {
        fprintf(stderr, "Mix_OpenAudio failed: %s\n", Mix_GetError());
        return false;
    }

    Mix_AllocateChannels(32);
    g_sound.initialized = true;
    g_sound.master_volume = MIX_MAX_VOLUME;
    Mix_Volume(-1, g_sound.master_volume);
    return true;
}

void sound_shutdown(void)
{
    if (!g_sound.initialized) {
        return;
    }

    sound_stop_all();

    for (int i = 0; i < SOUND_EFFECT_MAX; i++) {
        if (g_sound.sounds[i]) {
            Mix_FreeChunk(g_sound.sounds[i]);
            g_sound.sounds[i] = NULL;
        }
    }
    g_sound.sound_count = 0;

    if (g_sound.music) {
        Mix_FreeMusic(g_sound.music);
        g_sound.music = NULL;
    }

    Mix_CloseAudio();
    memset(&g_sound, 0, sizeof(g_sound));
}

int sound_load_effect(int id, const void *data, size_t size)
{
    if (!g_sound.initialized || id < 0 || id >= SOUND_EFFECT_MAX) {
        return -1;
    }
    if (!data || size == 0 || size > (size_t)INT_MAX) {
        return -1;
    }

    if (g_sound.sounds[id]) {
        Mix_FreeChunk(g_sound.sounds[id]);
        g_sound.sounds[id] = NULL;
    }

    SDL_RWops *rw = SDL_RWFromConstMem(data, (int)size);
    if (!rw) {
        return -1;
    }

    Mix_Chunk *chunk = Mix_LoadWAV_RW(rw, 1);
    if (!chunk) {
        fprintf(stderr, "Failed to load sound %d: %s\n", id, Mix_GetError());
        g_sound.sounds[id] = NULL;
        return -1;
    }

    g_sound.sounds[id] = chunk;
    if (id >= g_sound.sound_count) {
        g_sound.sound_count = id + 1;
    }
    return 0;
}

int sound_play_effect(int id, int volume)
{
    if (!g_sound.initialized || id < 0 || id >= SOUND_EFFECT_MAX) {
        return -1;
    }
    if (volume < 0 || volume > MIX_MAX_VOLUME) {
        return -1;
    }
    if (!g_sound.sounds[id]) {
        return -1;
    }

    int channel = Mix_PlayChannel(-1, g_sound.sounds[id], 0);
    if (channel >= 0) {
        Mix_Volume(channel, volume);
    }
    return channel;
}

int sound_load_music(const char *path)
{
    if (!g_sound.initialized || !path || !*path) {
        return -1;
    }

    if (g_sound.music) {
        Mix_FreeMusic(g_sound.music);
        g_sound.music = NULL;
    }

    g_sound.music = Mix_LoadMUS(path);
    if (!g_sound.music) {
        fprintf(stderr, "Failed to load music: %s\n", Mix_GetError());
        return -1;
    }
    return 0;
}

void sound_set_master_volume(int volume)
{
    if (!g_sound.initialized) {
        return;
    }
    if (volume < 0) volume = 0;
    if (volume > MIX_MAX_VOLUME) volume = MIX_MAX_VOLUME;

    g_sound.master_volume = volume;
    Mix_Volume(-1, volume);
    Mix_VolumeMusic(volume);
}
```

Teste headless para `--selftest` (pronto para colar, ex.: em `src/selftest.c`):

```c
#include "sound.h"
#include <assert.h>

int sound_selftest(void)
{
    static const unsigned char dummy[4] = { 0, 0, 0, 0 };

    /* init repetido */
    assert(sound_init() == true);
    assert(sound_init() == true);

    /* id invalido */
    assert(sound_load_effect(-1, dummy, sizeof(dummy)) == -1);
    assert(sound_load_effect(SOUND_EFFECT_MAX, dummy, sizeof(dummy)) == -1);
    assert(sound_play_effect(-1, 64) == -1);
    assert(sound_play_effect(SOUND_EFFECT_MAX, 64) == -1);

    /* NULL / size invalido */
    assert(sound_load_effect(0, NULL, sizeof(dummy)) == -1);
    assert(sound_load_effect(0, dummy, 0) == -1);
    assert(sound_load_music(NULL) == -1);
    assert(sound_load_music("") == -1);

    /* carga valida para testar volume */
    assert(sound_load_effect(0, dummy, sizeof(dummy)) == 0);

    /* volume fora de faixa */
    assert(sound_play_effect(0, -1) == -1);
    assert(sound_play_effect(0, MIX_MAX_VOLUME + 1) == -1);
    assert(sound_play_effect(0, 64) >= 0);

    /* uso apos shutdown */
    sound_shutdown();
    sound_shutdown();
    assert(sound_get_status() == SOUND_STATUS_SHUTDOWN);
    assert(sound_load_effect(0, dummy, sizeof(dummy)) == -1);
    assert(sound_play_effect(0, 64) == -1);
    assert(sound_load_music("track") == -1);

    /* reinit limpo */
    assert(sound_init() == true);
    sound_shutdown();
    return 0;
}
```
