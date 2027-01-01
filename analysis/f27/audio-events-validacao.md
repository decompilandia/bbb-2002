# frente 27 - audio-events-validacao (beam)

TAREFA: auditar audio_events: evento invalido, volume fora de faixa, NULL.

---

| Bug | Cenario | Correcao minima (C) |
|---|---|---|
| Evento invalido / id fora do banco | `audio_event(-1)`, `AUDIO_EV_MAX`, evento nao mapeado ou `id >= sound_bank.count` chega em `audio_mixer_effect` | validar `ev` e `id` antes do mixer |
| Volume fora de faixa + lock NULL antes de init | `audio_events_set_volume(-1/1000)` com audio nao inicializado chama `sdl_dyn_audio_lock()` possivelmente NULL | clampar globais sempre; tocar mixer so se `initialized` |
| Shutdown nao idempotente / erro SDL NULL | `audio_events_shutdown()` duas vezes; `sdl_dyn_audio_error()` NULL no `fprintf` | early return se nao inicializado; fallback `"erro SDL"` |

```c
void audio_event(int ev)
{
    int id;
    if (ev < 0 || ev >= AUDIO_EV_MAX) return;
    id = audio_event_sound(ev);
    if (!initialized || id < 0 || (unsigned)id >= sound_bank.count) return;
    sdl_dyn_audio_lock();
    (void)audio_mixer_effect(&mixer, (unsigned)id);
    sdl_dyn_audio_unlock();
}
```

```c
bool audio_events_init(void)
{
    ...
    if (!sdl_dyn_audio_open(callback, &mixer)) {
        const char *err = sdl_dyn_audio_error();
        fprintf(stderr, "[AUDIO] %s; audio desativado\n", err ? err : "erro SDL");
        goto fail;
    }
    ...
}
```

```c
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
    if (!value) memset(mixer.voices, 0, sizeof mixer.voices);
    sdl_dyn_audio_unlock();
}

void audio_events_shutdown(void)
{
    if (!initialized) return;
    sdl_dyn_audio_close();
    initialized = false;
    audio_bank_free(&sound_bank);
    audio_bank_free(&music_bank);
    memset(&mixer, 0, sizeof mixer);
}
```

```c
/* audio_events.h */
int audio_events_selftest(void);
```

```c
int audio_events_selftest(void)
{
    audio_events_shutdown();
    audio_event(-1);
    audio_event(AUDIO_EV_MAX);
    audio_events_set_volume(-10);
    if (volume != 0) return 0;
    audio_events_set_volume(1000);
    if (volume != 128) return 0;
    audio_events_set_enabled(false);
    if (enabled) return 0;
    audio_events_set_enabled(true);
    if (!enabled) return 0;
    audio_events_shutdown();
    audio_events_shutdown();
    return 1;
}
```

No `--selftest`, chamar `audio_events_selftest()`; em stub headless ele retorna `1` sem tocar mixer/lock NULL.
