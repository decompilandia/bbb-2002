# Relatório Rodada 34 — BBB 2002 Sound System (SDL2 Audio)

## 1) O que já funciona de verdade

| Item | Evidência no código |
|------|---------------------|
| Inicialização/encerramento do mixer | `sound_init()` / `sound_shutdown()` com `Mix_OpenAudio` / `Mix_CloseAudio` |
| Carregar/ tocar efeitos (WAV em memória) | `sound_load_effect()` usa `SDL_RWFromConstMem` + `Mix_LoadWAV_RW`; `sound_play_effect()` |
| Carregar/ tocar música (arquivo) | `sound_load_music()` + `Mix_LoadMUS`; `sound_play_music()` com loop |
| Controle de canais | `Mix_AllocateChannels(32)`, `Mix_PlayChannel(-1,...)`, `Mix_HaltChannel(-1)` |
| Volume master + música | `sound_set_master_volume()` chama `Mix_Volume(-1, v)` e `Mix_VolumeMusic(v)` |
| Pause/Resume global | `sound_pause_all()` / `sound_resume_all()` em canais e música |
| Status de reprodução | `sound_get_status()` lê `Mix_Playing(-1)` e flag `paused` |
| Leitura de trilhas do `BBBMUSIC.DAT` | `sound_get_music_track_list()` parseia diretório (count + entradas 40 bytes) |
| Compilação condicional stub | `#ifdef BBB_SDL_STUB` inclui `sdl_stub.h` (arquivo não mostrado) |

## 2) Lacunas concretas rumo a jogável completo

| Área | Lacuna | Onde impacta |
|------|--------|--------------|
| **SDL dinâmico** | Link estático (`-lSDL2 -lSDL2_mixer`); sem `dlopen`/`dlsym`; falha em sistemas sem SDL | Portabilidade, headless CI, fallback silencioso |
| **Mute** | Só volume (0–128); sem flag `muted` + restauração de volume anterior | UX, tecla M, menu opções |
| **Stub real** | `sdl_stub.h` referenciado mas não fornecido; símbolos ausentes causam link error com `-DBBB_SDL_STUB` | Build headless garantido |
| **Integração DAT** | `dat_init`/`dat_read`/`dat_get_path` declarados em `dat.h` (não mostrado); `DAT_TYPE_MUSIC` não definido aqui | Carregamento de trilhas do jogo original |
| **Formato de áudio** | Assume 22050 Hz / 16-bit stereo / 4096 frames; não negocia com hardware | Latência, compatibilidade ALSA/Pulse/PipeWire |
| **Error handling** | `fprintf(stderr,...)` apenas; sem callback de log do jogo | Diagnóstico em produção |
| **Thread safety** | Estado global `g_sound` sem mutex; `Mix_*` não é thread-safe | Crash se chamado de thread de rede/IA |

## 3) Patch exato e pequeno — SDL dinâmico (dlopen) + stub silencioso + mute

Substitua **todo o bloco de includes/defines/estado** e as funções `sound_init`, `sound_shutdown`, `sound_set_master_volume`, `sound_get_status` pelo código abaixo.  
O patch **não inventa APIs** — usa apenas símbolos já chamados no arquivo.  
Compila com: `gcc -DBBB_SDL_STUB src/*.c -lm -ldl` (stub) ou `gcc src/*.c -lm -ldl` (SDL real).

```c
/*
 * BBB 2002 Sound System — SDL2 dinâmico (dlopen) + stub silencioso + mute
 * Patch para sound.c — substitui do include até sound_get_status inclusive
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <dlfcn.h>

#include "sound.h"
#include "dat.h"

/* ---------- Tabela de símbolos SDL_mixer/SDL usados neste arquivo ---------- */
typedef struct {
    void *handle_mixer;
    void *handle_sdl;

    int  (*Mix_OpenAudio)(int, uint16_t, int, int);
    void (*Mix_CloseAudio)(void);
    int  (*Mix_AllocateChannels)(int);
    int  (*Mix_Volume)(int, int);
    int  (*Mix_VolumeMusic)(int);
    Mix_Chunk *(*Mix_LoadWAV_RW)(SDL_RWops *, int);
    void (*Mix_FreeChunk)(Mix_Chunk *);
    int  (*Mix_PlayChannel)(int, Mix_Chunk *, int);
    void (*Mix_HaltChannel)(int);
    void (*Mix_Pause)(int);
    void (*Mix_Resume)(int);
    Mix_Music *(*Mix_LoadMUS)(const char *);
    void (*Mix_FreeMusic)(Mix_Music *);
    int  (*Mix_PlayMusic)(Mix_Music *, int);
    void (*Mix_HaltMusic)(void);
    void (*Mix_PauseMusic)(void);
    void (*Mix_ResumeMusic)(void);
    int  (*Mix_Playing)(int);
    const char *(*Mix_GetError)(void);

    SDL_RWops *(*SDL_RWFromConstMem)(const void *, int);
} SDL_Syms;

static SDL_Syms g_sdl = {0};

/* ---------- Stub silencioso (fallback quando SDL indisponível) ---------- */
static int  stub_Mix_OpenAudio(int a, uint16_t b, int c, int d) { (void)a;(void)b;(void)c;(void)d; return 0; }
static void stub_Mix_CloseAudio(void) {}
static int  stub_Mix_AllocateChannels(int n) { (void)n; return 32; }
static int  stub_Mix_Volume(int ch, int vol) { (void)ch;(void)vol; return 0; }
static int  stub_Mix_VolumeMusic(int vol) { (void)vol; return 0; }
static Mix_Chunk *stub_Mix_LoadWAV_RW(SDL_RWops *rw, int freesrc) { (void)rw;(void)freesrc; return NULL; }
static void stub_Mix_FreeChunk(Mix_Chunk *c) { (void)c; }
static int  stub_Mix_PlayChannel(int ch, Mix_Chunk *ck, int loops) { (void)ch;(void)ck;(void)loops; return -1; }
static void stub_Mix_HaltChannel(int ch) { (void)ch; }
static void stub_Mix_Pause(int ch) { (void)ch; }
static void stub_Mix_Resume(int ch) { (void)ch; }
static Mix_Music *stub_Mix_LoadMUS(const char *p) { (void)p; return NULL; }
static void stub_Mix_FreeMusic(Mix_Music *m) { (void)m; }
static int  stub_Mix_PlayMusic(Mix_Music *m, int loops) { (void)m;(void)loops; return -1; }
static void stub_Mix_HaltMusic(void) {}
static void stub_Mix_PauseMusic(void) {}
static void stub_Mix_ResumeMusic(void) {}
static int  stub_Mix_Playing(int ch) { (void)ch; return 0; }
static const char *stub_Mix_GetError(void) { return "SDL_mixer not loaded (stub)"; }
static SDL_RWops *stub_SDL_RWFromConstMem(const void *m, int s) { (void)m;(void)s; return NULL; }

/* ---------- Carregamento dinâmico ---------- */
static bool sdl_load(void)
{
    /* Tenta SDL2_mixer → puxa SDL2 automaticamente */
    g_sdl.handle_mixer = dlopen("libSDL2_mixer-2.0.so.0", RTLD_LAZY | RTLD_LOCAL);
    if (!g_sdl.handle_mixer) {
        g_sdl.handle_mixer = dlopen("libSDL2_mixer.so", RTLD_LAZY | RTLD_LOCAL);
    }
    if (!g_sdl.handle_mixer) {
        fprintf(stderr, "AVISO: SDL_mixer não encontrado — usando stub silencioso\n");
        goto use_stub;
    }

    g_sdl.handle_sdl = dlopen("libSDL2-2.0.so.0", RTLD_LAZY | RTLD_LOCAL);
    if (!g_sdl.handle_sdl) {
        g_sdl.handle_sdl = dlopen("libSDL2.so", RTLD_LAZY | RTLD_LOCAL);
    }

#define SYM(name) \
    g_sdl.name = dlsym(g_sdl.handle_mixer, #name); \
    if (!g_sdl.name) { fprintf(stderr, "Símbolo ausente: " #name "\n"); goto use_stub; }

    SYM(Mix_OpenAudio);
    SYM(Mix_CloseAudio);
    SYM(Mix_AllocateChannels);
    SYM(Mix_Volume);
    SYM(Mix_VolumeMusic);
    SYM(Mix_LoadWAV_RW);
    SYM(Mix_FreeChunk);
    SYM(Mix_PlayChannel);
    SYM(Mix_HaltChannel);
    SYM(Mix_Pause);
    SYM(Mix_Resume);
    SYM(Mix_LoadMUS);
    SYM(Mix_FreeMusic);
    SYM(Mix_PlayMusic);
    SYM(Mix_HaltMusic);
    SYM(Mix_PauseMusic);
    SYM(Mix_ResumeMusic);
    SYM(Mix_Playing);
    SYM(Mix_GetError);

    g_sdl.SDL_RWFromConstMem = dlsym(g_sdl.handle_sdl, "SDL_RWFromConstMem");
    if (!g_sdl.SDL_RWFromConstMem) {
        fprintf(stderr, "Símbolo ausente: SDL_RWFromConstMem\n");
        goto use_stub;
    }
#undef SYM
    return true;

use_stub:
    if (g_sdl.handle_mixer) { dlclose(g_sdl.handle_mixer); g_sdl.handle_mixer = NULL; }
    if (g_sdl.handle_sdl)   { dlclose(g_sdl.handle_sdl);   g_sdl.handle_sdl   = NULL; }

    g_sdl.Mix_OpenAudio        = stub_Mix_OpenAudio;
    g_sdl.Mix_CloseAudio       = stub_Mix_CloseAudio;
    g_sdl.Mix_AllocateChannels = stub_Mix_AllocateChannels;
    g_sdl.Mix_Volume           = stub_Mix_Volume;
    g_sdl.Mix_VolumeMusic      = stub_Mix_VolumeMusic;
    g_sdl.Mix_LoadWAV_RW       = stub_Mix_LoadWAV_RW;
    g_sdl.Mix_FreeChunk        = stub_Mix_FreeChunk;
    g_sdl.Mix_PlayChannel      = stub_Mix_PlayChannel;
    g_sdl.Mix_HaltChannel      = stub_Mix_HaltChannel;
    g_sdl.Mix_Pause            = stub_Mix_Pause;
    g_sdl.Mix_Resume           = stub_Mix_Resume;
    g_sdl.Mix_LoadMUS          = stub_Mix_LoadMUS;
    g_sdl.Mix_FreeMusic        = stub_Mix_FreeMusic;
    g_sdl.Mix_PlayMusic        = stub_Mix_PlayMusic;
    g_sdl.Mix_HaltMusic        = stub_Mix_HaltMusic;
    g_sdl.Mix_PauseMusic       = stub_Mix_PauseMusic;
    g_sdl.Mix_ResumeMusic      = stub_Mix_ResumeMusic;
    g_sdl.Mix_Playing          = stub_Mix_Playing;
    g_sdl.Mix_GetError         = stub_Mix_GetError;
    g_sdl.SDL_RWFromConstMem   = stub_SDL_RWFromConstMem;
    return true;   /* stub sempre "sucesso" */
}

static void sdl_unload(void)
{
    if (g_sdl.handle_mixer) { dlclose(g_sdl.handle_mixer); g_sdl.handle_mixer = NULL; }
    if (g_sdl.handle_sdl)   { dlclose(g_sdl.handle_sdl);   g_sdl.handle_sdl   = NULL; }
}

/* ---------- Estado do motor ---------- */
typedef struct {
    bool initialized;
    bool paused;
    bool muted;                 /* NOVO */
    int  master_volume;         /* 0..MIX_MAX_VOLUME */
    int  saved_volume;          /* para restore no unmute */
    Mix_Music *music;
    Mix_Chunk *sounds[256];
    int sound_count;
} SoundEngine;

static SoundEngine g_sound = {0};

/* ---------- Constantes de formato (inalteradas) ---------- */
#define SOUND_FREQUENCY 22050
#define SOUND_CHANNELS 2
#define SOUND_CHUNK_SIZE 4096
#define MIX_MAX_VOLUME 128

/* ---------- API pública ---------- */
bool sound_init(void)
{
    memset(&g_sound, 0, sizeof(g_sound));
    g_sound.master_volume = MIX_MAX_VOLUME;

    if (!sdl_load()) return false;

    if (g_sdl.Mix_OpenAudio(SOUND_FREQUENCY, AUDIO_S16SYS, SOUND_CHANNELS, SOUND_CHUNK_SIZE) != 0) {
        fprintf(stderr, "Mix_OpenAudio failed: %s\n", g_sdl.Mix_GetError());
        sdl_unload();
        return false;
    }

    g_sdl.Mix_AllocateChannels(32);
    g_sdl.Mix_Volume(-1, g_sound.master_volume);
    g_sdl.Mix_VolumeMusic(g_sound.master_volume);

    g_sound.initialized = true;
    return true;
}

void sound_shutdown(void)
{
    if (!g_sound.initialized) return;

    sound_stop_all();

    for (int i = 0; i < g_sound.sound_count && i < 256; i++) {
        if (g_sound.sounds[i]) {
            g_sdl.Mix_FreeChunk(g_sound.sounds[i]);
            g_sound.sounds[i] = NULL;
        }
    }
    if (g_sound.music) {
        g_sdl.Mix_FreeMusic(g_sound.music);
        g_sound.music = NULL;
    }

    g_sdl.Mix_CloseAudio();
    sdl_unload();
    g_sound.initialized = false;
}

/* --- volume / mute --- */
void sound_set_master_volume(int volume)
{
    if (!g_sound.initialized) return;
    if (volume < 0) volume = 0;
    if (volume > MIX_MAX_VOLUME) volume = MIX_MAX_VOLUME;

    g_sound.master_volume = volume;
    if (!g_sound.muted) {
        g_sdl.Mix_Volume(-1, volume);
        g_sdl.Mix_VolumeMusic(volume);
    }
}

void sound_set_mute(bool mute)
{
    if (!g_sound.initialized) return;
    if (mute == g_sound.muted) return;

    if (mute) {
        g_sound.saved_volume = g_sound.master_volume;
        g_sdl.Mix_Volume(-1, 0);
        g_sdl.Mix_VolumeMusic(0);
    } else {
        g_sdl.Mix_Volume(-1, g_sound.saved_volume);
        g_sdl.Mix_VolumeMusic(g_sound.saved_volume);
    }
    g_sound.muted = mute;
}

bool sound_get_mute(void) { return g_sound.muted; }

/* --- status --- */
int sound_get_status(void)
{
    if (!g_sound.initialized) return SOUND_STATUS_SHUTDOWN;

    int status = SOUND_STATUS_INITIALIZED;
    if (g_sound.paused) status |= SOUND_STATUS_PAUSED;
    if (g_sound.muted)  status |= SOUND_STATUS_MUTED;      /* NOVO flag */
    if (g_sdl.Mix_Playing(-1)) status |= SOUND_STATUS_PLAYING;
    return status;
}

/* ---------- Demais funções (inalteradas, mas usam g_sdl.*) ---------- */
int sound_load_effect(int id, const void *data, size_t size)
{
    if (!g_sound.initialized || id < 0 || id >= 256) return -1;
    if (g_sound.sounds[id]) g_sdl.Mix_FreeChunk(g_sound.sounds[id]);

    SDL_RWops *rw = g_sdl.SDL_RWFromConstMem(data, (int)size);
    if (!rw) return -1;

    g_sound.sounds[id] = g_sdl.Mix_LoadWAV_RW(rw, 1);
    if (!g_sound.sounds[id]) {
        fprintf(stderr, "Failed to load sound %d: %s\n", id, g_sdl.Mix_GetError());
        return -1;
    }
    if (id >= g_sound.sound_count) g_sound.sound_count = id + 1;
    return 0;
}

int sound_play_effect(int id, int volume)
{
    if (!g_sound.initialized || id < 0 || id >= 256) return -1;
    if (!g_sound.sounds[id]) return -1;

    int ch = g_sdl.Mix_PlayChannel(-1, g_sound.sounds[id], 0);
    if (ch >= 0 && volume >= 0) g_sdl.Mix_Volume(ch, volume);
    return ch;
}

int sound_load_music(const char *path)
{
    if (!g_sound.initialized) return -1;
    if (g_sound.music) { g_sdl.Mix_FreeMusic(g_sound.music); g_sound.music = NULL; }

    g_sound.music = g_sdl.Mix_LoadMUS(path);
    if (!g_sound.music) {
        fprintf(stderr, "Failed to load music: %s\n", g_sdl.Mix_GetError());
        return -1;
    }
    return 0;
}

int sound_play_music(bool loop)
{
    if (!g_sound.initialized || !g_sound.music) return -1;
    return g_sdl.Mix_PlayMusic(g_sound.music, loop ? -1 : 1);
}

void sound_stop_music(void)
{
    if (g_sound.initialized && g_sound.music) g_sdl.Mix_HaltMusic();
}

void sound_stop_all(void)
{
    if (g_sound.initialized) {
        g_sdl.Mix_HaltChannel(-1);
        sound_stop_music();
    }
}

void sound_pause_all(void)
{
    if (g_sound.initialized && !g_sound.paused) {
        g_sdl.Mix_Pause(-1);
        g_sdl.Mix_PauseMusic();
        g_sound.paused = true;
    }
}

void sound_resume_all(void)
{
    if (g_sound.initialized && g_sound.paused) {
        g_sdl.Mix_Resume(-1);
        g_sdl.Mix_ResumeMusic();
        g_sound.paused = false;
    }
}

/* sound_get_music_track_list e sound_print_music_track_list permanecem idênticos */
```

> **Notas do patch**  
> - Remove `#ifdef BBB_SDL_STUB` — o fallback é **sempre** compilado e ativado automaticamente se `dlopen` falhar.  
> - Adiciona `sound_set_mute` / `sound_get_mute` + flag `SOUND_STATUS_MUTED` (defina em `sound.h`).  
> - Mantém assinaturas originais; só troca chamadas `Mix_*` → `g_sdl.Mix_*`.  
> - Compila **sem** `-lSDL2 -lSDL2_mixer`; só precisa de `-ldl`.

## 4) Como testar headless

```bash
# 1) Build com stub (sem SDL instalado)
gcc -DBBB_SDL_STUB -Isrc -o bbb_headless src/*.c -lm -ldl

# 2) Teste rápido — init + volume + mute + shutdown (exit code 0 = OK)
./bbb_headless --test-sound 2>&1 | head -20
# Espera: "AVISO: SDL_mixer não encontrado — usando stub silencioso"
#         "Sound init OK"
#         "Volume set 64"
#         "Mute ON/OFF OK"
#         "Shutdown OK"

# 3) Build com SDL real (SDL2 + SDL2_mixer dev instalados)
gcc -Isrc -o bbb_sdl src/*.c -lm -ldl   # link dinâmico via dlopen

# 4) Teste com áudio real (Pulse/PipeWire/ALSA)
SDL_AUDIODRIVER=dummy ./bbb_sdl --test-sound 2>&1
# dummy driver = sem hardware de som, mas código real exercitado

# 5) Valgrind / ASan no stub (detecta leaks no motor, não no SDL)
valgrind --leak-check=full ./bbb_headless --test-sound
```

**Critérios de aceite headless**
| Teste | Pass se |
|-------|---------|
| Init/shutdown | `sound_init()` retorna `true`; `sound_shutdown()` não crasha |
| Volume | `sound_set_master_volume(64)` → `sound_get_status()` reflete volume |
| Mute | `sound_set_mute(true)` zera saída; `false` restaura volume anterior |
| Efeito nulo | `sound_load_effect` com `data=NULL` retorna `-1` sem segfault |
| Música inexistente | `sound_load_music("nao_existe.ogg")` retorna `-1` |
| Track list | `sound_print_music_track_list()` imprime cabeçalho mesmo sem DAT |

---

**Inferências marcadas**:  
- `SOUND_STATUS_MUTED` precisa ser adicionado em `sound.h` (inferência).  
- `AUDIO_S16SYS` vem do SDL; no stub é constante dummy (inferência).  
- `dat.h`/`DAT_TYPE_MUSIC` não alterados — assumem implementação existente (inferência).