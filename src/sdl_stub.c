/*
 * BBB 2002 SDL Stub Implementation
 * Provides minimal SDL function stubs for headless compilation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* SDL type stubs */
typedef struct SDL_Window SDL_Window;
typedef struct SDL_Renderer SDL_Renderer;
typedef struct SDL_Texture SDL_Texture;
typedef struct SDL_Surface SDL_Surface;
typedef struct _SDL_AudioSpec SDL_AudioSpec;
typedef struct Mix_Chunk Mix_Chunk;
typedef struct Mix_Music Mix_Music;

/* SDL constants */
#define SDL_INIT_VIDEO 0x00000020
#define SDL_INIT_AUDIO 0x00000010
#define SDL_INIT_EVENTS 0x00004000

#define SDL_WINDOW_SHOWN 0x00000004
#define SDL_WINDOW_FULLSCREEN 0x00000001

#define SDL_RENDERER_ACCELERATED 0x00000002
#define SDL_RENDERER_PRESENTVSYNC 0x00000004

#define SDL_QUIT 0x100

typedef enum {
    SDL_SCANCODE_UNKNOWN = 0,
    SDL_SCANCODE_ESCAPE = 41,
    SDL_SCANCODE_UP = 82,
    SDL_SCANCODE_DOWN = 81,
    SDL_SCANCODE_LEFT = 80,
    SDL_SCANCODE_RIGHT = 79,
    SDL_SCANCODE_RETURN = 40,
    SDL_SCANCODE_SPACE = 44
} SDL_Scancode;

typedef enum {
    SDL_KEYDOWN = 0x300,
    SDL_KEYUP = 0x301,
    SDL_MOUSEMOTION = 0x400,
    SDL_MOUSEBUTTONDOWN = 0x401,
    SDL_MOUSEBUTTONUP = 0x402
} SDL_EventType;

typedef struct SDL_Keysym {
    SDL_Scancode scancode;
    int sym;
    int mod;
} SDL_Keysym;

typedef struct SDL_KeyboardEvent {
    SDL_EventType type;
    unsigned int timestamp;
    unsigned int windowID;
    int state;
    int repeat;
    SDL_Keysym keysym;
} SDL_KeyboardEvent;

typedef struct SDL_MouseButtonEvent {
    SDL_EventType type;
    unsigned int timestamp;
    unsigned int windowID;
    int which;
    int button;
    int state;
    int clicks;
    int x;
    int y;
} SDL_MouseButtonEvent;

typedef struct SDL_MouseMotionEvent {
    SDL_EventType type;
    unsigned int timestamp;
    unsigned int windowID;
    int which;
    int state;
    int x;
    int y;
    int xrel;
    int yrel;
} SDL_MouseMotionEvent;

typedef union SDL_Event {
    SDL_EventType type;
    SDL_KeyboardEvent key;
    SDL_MouseButtonEvent button;
    SDL_MouseMotionEvent motion;
} SDL_Event;

/* SDL function stubs */
int SDL_Init(unsigned int flags) {
    (void)flags;
    printf("[SDL_STUB] SDL_Init(0x%x) -> 0 (success)\n", flags);
    return 0;
}

void SDL_Quit(void) {
    printf("[SDL_STUB] SDL_Quit()\n");
}

SDL_Window *SDL_CreateWindow(const char *title, int x, int y, int w, int h, unsigned int flags) {
    (void)title; (void)x; (void)y; (void)w; (void)h; (void)flags;
    printf("[SDL_STUB] SDL_CreateWindow(%s, %d, %d, %d, %d, 0x%x) -> window\n", title, x, y, w, h, flags);
    return (SDL_Window*)1;
}

void SDL_DestroyWindow(SDL_Window *window) {
    (void)window;
    printf("[SDL_STUB] SDL_DestroyWindow()\n");
}

SDL_Renderer *SDL_CreateRenderer(SDL_Window *window, int index, unsigned int flags) {
    (void)window; (void)index; (void)flags;
    printf("[SDL_STUB] SDL_CreateRenderer() -> renderer\n");
    return (SDL_Renderer*)2;
}

void SDL_DestroyRenderer(SDL_Renderer *renderer) {
    (void)renderer;
    printf("[SDL_STUB] SDL_DestroyRenderer()\n");
}

int SDL_RenderClear(SDL_Renderer *renderer) {
    (void)renderer;
    return 0;
}

void SDL_RenderPresent(SDL_Renderer *renderer) {
    (void)renderer;
}

int SDL_PollEvent(SDL_Event *event) {
    (void)event;
    return 0;
}

void SDL_Delay(unsigned int ms) {
    (void)ms;
}

unsigned int SDL_GetTicks(void) {
    static unsigned int ticks = 0;
    ticks += 16;
    return ticks;
}

/* SDL_mixer stubs */
int Mix_OpenAudio(int frequency, unsigned short format, int channels, int chunksize) {
    (void)frequency; (void)format; (void)channels; (void)chunksize;
    printf("[SDL_STUB] Mix_OpenAudio()\n");
    return 0;
}

void Mix_CloseAudio(void) {
    printf("[SDL_STUB] Mix_CloseAudio()\n");
}

Mix_Chunk *Mix_LoadWAV_RW(void *src, int freesrc) {
    (void)src; (void)freesrc;
    return NULL;
}

Mix_Music *Mix_LoadMUS(const char *file) {
    (void)file;
    return NULL;
}

void Mix_FreeChunk(Mix_Chunk *chunk) {
    (void)chunk;
}

void Mix_FreeMusic(Mix_Music *music) {
    (void)music;
}

int Mix_PlayChannel(int channel, Mix_Chunk *chunk, int loops) {
    (void)channel; (void)chunk; (void)loops;
    return -1;
}

int Mix_PlayMusic(Mix_Music *music, int loops) {
    (void)music; (void)loops;
    return -1;
}

void Mix_PauseMusic(void) {}
void Mix_ResumeMusic(void) {}
int Mix_HaltMusic(void) { return 0; }

int Mix_Init(int flags) {
    (void)flags;
    return 0;
}

void Mix_Quit(void) {}
