# frente 25 - sound-validacao (beam)

TAREFA: auditar sound: id de som invalido, volume fora de faixa, parar invalido.

---

| Bug | Cenário | Correção mínima |
|---|---|---|
| Ponteiro pendente após free em falha de recarga | `sound_load_effect(0, dados_validos,...)` e depois `sound_load_effect(0, NULL, 0)`: chunk liberado, mas `sounds[0]` não vira `NULL` | Após `Mix_FreeChunk`, fazer `g_sound.sounds[id] = NULL;` e validar `data/size` |
| Volume acima do máximo em efeito | `sound_play_effect(id, 1000)` passa valor fora da faixa para `Mix_Volume` | `if (volume > MIX_MAX_VOLUME) volume = MIX_MAX_VOLUME;` |
| Volume mestre sem faixa | `sound_set_master_volume(-1)` ou `(..., 1000)` corrompe `master_volume` | Clamp para `0..MIX_MAX_VOLUME` |
| Estado pausado após parar tudo | `sound_pause_all(); sound_stop_all();` deixa `paused == true` | Em `sound_stop_all()`: `g_sound.paused = false;` |
| Contagem/índice em shutdown | `sound_count` corrompido `> 256` causa acesso fora de `sounds[256]` | Limitar `count` para `0..256` |
| id inválido | Validação `0..255` já existe em load/play; sem correção adicional | Nenhuma |

Correções prontas para colar:

```c
int sound_load_effect(int id, const void *data, size_t size)
{
    if (!g_sound.initialized || id < 0 || id >= 256) {
        return -1;
    }
    if (!data || size == 0) {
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

    g_sound.sounds[id] = Mix_LoadWAV_RW(rw, 1);
    if (!g_sound.sounds[id]) {
        fprintf(stderr, "Failed to load sound %d: %s\n", id, Mix_GetError());
        return -1;
    }

    if (id >= g_sound.sound_count) {
        g_sound.sound_count = id + 1;
    }

    return 0;
}

int sound_play_effect(int id, int volume)
{
    if (!g_sound.initialized || id < 0 || id >= 256) {
        return -1;
    }

    if (!g_sound.sounds[id]) {
        return -1;
    }

    if (volume > MIX_MAX_VOLUME) {
        volume = MIX_MAX_VOLUME;
    }

    int channel = Mix_PlayChannel(-1, g_sound.sounds[id], 0);
    if (channel >= 0 && volume >= 0) {
        Mix_Volume(channel, volume);
    }

    return channel;
}

void sound_set_master_volume(int volume)
{
    if (!g_sound.initialized) {
        return;
    }

    if (volume < 0) {
        volume = 0;
    }
    if (volume > MIX_MAX_VOLUME) {
        volume = MIX_MAX_VOLUME;
    }

    g_sound.master_volume = volume;
    Mix_Volume(-1, volume);
    Mix_VolumeMusic(volume);
}

void sound_stop_all(void)
{
    if (g_sound.initialized) {
        Mix_HaltChannel(-1);
        sound_stop_music();
        g_sound.paused = false;
    }
}

void sound_shutdown(void)
{
    if (!g_sound.initialized) {
        return;
    }

    sound_stop_all();

    int count = g_sound.sound_count;
    if (count < 0) count = 0;
    if (count > 256) count = 256;

    for (int i = 0; i < count; i++) {
        if (g_sound.sounds[i]) {
            Mix_FreeChunk(g_sound.sounds[i]);
            g_sound.sounds[i] = NULL;
        }
    }

    if (g_sound.music) {
        Mix_FreeMusic(g_sound.music);
        g_sound.music = NULL;
    }

    Mix_CloseAudio();
    g_sound.initialized = false;
}
```

Teste headless `--selftest`:

```c
/* sound.c */
int sound_selftest(void)
{
    if (!sound_init()) {
        return 1;
    }

    static const unsigned char dummy[4] = { 0, 0, 0, 0 };

    if (sound_load_effect(-1, dummy, sizeof(dummy)) != -1) return 1;
    if (sound_load_effect(256, dummy, sizeof(dummy)) != -1) return 1;
    if (sound_play_effect(-1, 64) != -1) return 1;
    if (sound_play_effect(256, 64) != -1) return 1;
    if (sound_load_effect(0, NULL, 4) != -1) return 1;
    if (sound_load_effect(0, dummy, 0) != -1) return 1;

    sound_set_master_volume(-1);
    sound_set_master_volume(10000);

    sound_pause_all();
    sound_stop_all();
    if (sound_get_status() & SOUND_STATUS_PAUSED) {
        return 1;
    }

    sound_shutdown();
    return 0;
}
```

```c
/* main.c */
extern int sound_selftest(void);

/* dentro de main, antes do loop principal */
if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
    return sound_selftest();
}
```
