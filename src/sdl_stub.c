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
typedef struct SDL_RWops SDL_RWops;
typedef struct {int x,y,w,h;} SDL_Rect;

/* SDL constants */
#define SDL_INIT_VIDEO 0x00000020
#define SDL_INIT_AUDIO 0x00000010
#define SDL_INIT_EVENTS 0x00004000
#define SDL_INIT_TIMER 0x00000001

#define SDL_WINDOW_SHOWN 0x00000004
#define SDL_WINDOW_FULLSCREEN 0x00000001
#define SDL_WINDOW_RESIZABLE 0x00000020

#define SDL_RENDERER_ACCELERATED 0x00000002
#define SDL_RENDERER_PRESENTVSYNC 0x00000004

#define SDL_QUIT 0x100
#define SDL_WINDOWEVENT 0x200

#define SDL_WINDOWEVENT_SIZE_CHANGED 0

#define SDL_PIXELFORMAT_RGBA32 372645892
#define SDL_PIXELFORMAT_RGB888 37012

#define SDL_TEXTUREACCESS_STATIC 0
#define SDL_TEXTUREACCESS_STREAMING 1
#define SDL_TEXTUREACCESS_TARGET 2

#define SDL_BLENDMODE_BLEND 1
#define SDL_BLENDMODE_NONE 0

#define SDLK_ESCAPE 27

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

typedef struct SDL_WindowEvent {
    SDL_EventType type;
    unsigned int timestamp;
    unsigned int windowID;
    int event;
    int data1;
    int data2;
} SDL_WindowEvent;

typedef union SDL_Event {
    SDL_EventType type;
    SDL_KeyboardEvent key;
    SDL_MouseButtonEvent button;
    SDL_MouseMotionEvent motion;
    SDL_WindowEvent window;
} SDL_Event;

/* Surface structure for stub */
struct SDL_Surface {
    int w;
    int h;
    int pitch;
    void *pixels;
    unsigned int flags;
    unsigned int format;
    int refcount;
};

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

const char *SDL_GetError(void) {
    return "SDL stub error";
}

/* Texture functions */
SDL_Texture *SDL_CreateTexture(SDL_Renderer *renderer, unsigned int format, int access, int w, int h) {
    (void)renderer; (void)format; (void)access; (void)w; (void)h;
    printf("[SDL_STUB] SDL_CreateTexture() -> texture\n");
    return (SDL_Texture*)3;
}

void SDL_DestroyTexture(SDL_Texture *texture) {
    (void)texture;
    printf("[SDL_STUB] SDL_DestroyTexture()\n");
}

int SDL_SetTextureBlendMode(SDL_Texture *texture, int blendMode) {
    (void)texture; (void)blendMode;
    return 0;
}

int SDL_SetTextureColorMod(SDL_Texture *texture, unsigned char r, unsigned char g, unsigned char b) {
    (void)texture; (void)r; (void)g; (void)b;
    return 0;
}

int SDL_RenderCopy(SDL_Renderer *renderer, SDL_Texture *texture, const void *srcrect, const void *dstrect) {
    (void)renderer; (void)texture; (void)srcrect; (void)dstrect;
    return 0;
}

SDL_Texture *SDL_CreateTextureFromSurface(SDL_Renderer *renderer, SDL_Surface *surface) {
    (void)renderer; (void)surface;
    printf("[SDL_STUB] SDL_CreateTextureFromSurface() -> texture\n");
    return (SDL_Texture*)4;
}

/* Surface functions */
SDL_Surface *SDL_CreateRGBSurface(unsigned int flags, int width, int height, int depth, unsigned int Rmask, unsigned int Gmask, unsigned int Bmask, unsigned int Amask) {
    (void)flags; (void)depth; (void)Rmask; (void)Gmask; (void)Bmask; (void)Amask;
    SDL_Surface *surface = (SDL_Surface*)malloc(sizeof(SDL_Surface));
    if (surface) {
        surface->w = width;
        surface->h = height;
        surface->pitch = width * 4;
        surface->pixels = malloc(width * height * 4);
        surface->refcount = 1;
    }
    printf("[SDL_STUB] SDL_CreateRGBSurface(%d, %d) -> surface\n", width, height);
    return surface;
}

void SDL_FreeSurface(SDL_Surface *surface) {
    if (surface) {
        if (surface->pixels) free(surface->pixels);
        free(surface);
    }
    printf("[SDL_STUB] SDL_FreeSurface()\n");
}

int SDL_LockSurface(SDL_Surface *surface) {
    (void)surface;
    return 0;
}

void SDL_UnlockSurface(SDL_Surface *surface) {
    (void)surface;
}

int SDL_MUSTLOCK(SDL_Surface *surface) {
    (void)surface;
    return 0;
}

SDL_RWops *SDL_RWFromConstMem(const void *mem, int size) {
    (void)mem; (void)size;
    return (SDL_RWops*)5;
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
int Mix_HaltChannel(int channel) { (void)channel; return 0; }

int Mix_Init(int flags) {
    (void)flags;
    return 0;
}

void Mix_Quit(void) {}

const char *Mix_GetError(void) {
    return "Mixer stub error";
}

int Mix_AllocateChannels(int numchans) {
    (void)numchans;
    return 8;
}

int Mix_Volume(int channel, int volume) {
    (void)channel; (void)volume;
    return 128;
}

int Mix_VolumeMusic(int volume) {
    (void)volume;
    return 128;
}

void Mix_Pause(int channel) {
    (void)channel;
}

void Mix_Resume(int channel) {
    (void)channel;
}

int Mix_Playing(int channel) {
    (void)channel;
    return 0;
}

int SDL_UpdateTexture(SDL_Texture *t,const SDL_Rect *r,const void *p,int pitch){(void)t;(void)r;(void)p;(void)pitch;return 0;}

void SDL_RaiseWindow(SDL_Window *w){(void)w;}
const char *SDL_GetCurrentVideoDriver(void){return "stub";}
