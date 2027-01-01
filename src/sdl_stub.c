/* SDL2 runtime bridge for machines with the runtime but no development
 * headers. Headless commands never initialize SDL or require a display. */
#include "sdl_stub.h"
#include <dlfcn.h>
#include <stdio.h>
static void *library;
static const char *runtime_error = "SDL2 runtime indisponivel (instale libsdl2-2.0-0)";
static void *symbol(const char *name) { return library ? dlsym(library, name) : NULL; }
int SDL_Init(uint32_t flags) {
    library = dlopen("libSDL2-2.0.so.0", RTLD_NOW|RTLD_LOCAL);
    if (!library) return -1;
    int (*fn)(uint32_t) = symbol("SDL_Init");
    return fn ? fn(flags) : -1;
}
const char *SDL_GetError(void) {
    const char *(*fn)(void) = symbol("SDL_GetError"); return fn ? fn() : runtime_error;
}
#define VOID_CALL(name, args, types, values) void name args { void (*fn) types = symbol(#name); if (fn) fn values; }
#define INT_CALL(name, args, types, values) int name args { int (*fn) types = symbol(#name); return fn ? fn values : -1; }
#define PTR_CALL(type, name, args, types, values) type name args { type (*fn) types = symbol(#name); return fn ? fn values : NULL; }
VOID_CALL(SDL_Quit, (void), (void), ())
PTR_CALL(SDL_Window *, SDL_CreateWindow, (const char *t,int x,int y,int w,int h,uint32_t f), (const char *,int,int,int,int,uint32_t), (t,x,y,w,h,f))
VOID_CALL(SDL_DestroyWindow, (SDL_Window *w), (SDL_Window *), (w))
VOID_CALL(SDL_GetWindowSize, (SDL_Window *win,int *w,int *h), (SDL_Window *,int *,int *), (win,w,h))
VOID_CALL(SDL_RaiseWindow, (SDL_Window *w), (SDL_Window *), (w))
PTR_CALL(const char *, SDL_GetCurrentVideoDriver, (void), (void), ())
PTR_CALL(SDL_Renderer *, SDL_CreateRenderer, (SDL_Window *w,int i,uint32_t f), (SDL_Window *,int,uint32_t), (w,i,f))
VOID_CALL(SDL_DestroyRenderer, (SDL_Renderer *r), (SDL_Renderer *), (r))
INT_CALL(SDL_SetRenderDrawColor, (SDL_Renderer *r,uint8_t a,uint8_t b,uint8_t c,uint8_t d), (SDL_Renderer *,uint8_t,uint8_t,uint8_t,uint8_t), (r,a,b,c,d))
INT_CALL(SDL_RenderClear, (SDL_Renderer *r), (SDL_Renderer *), (r))
/* SDL's RenderPresent returns void. Keep the historical wrapper signature. */
int SDL_RenderPresent(SDL_Renderer *r) { void (*fn)(SDL_Renderer *) = symbol("SDL_RenderPresent"); if (fn) fn(r); return 0; }
INT_CALL(SDL_RenderCopy, (SDL_Renderer *r,SDL_Texture *t,const void *a,const void *b), (SDL_Renderer *,SDL_Texture *,const void *,const void *), (r,t,a,b))
PTR_CALL(SDL_Texture *, SDL_CreateTexture, (SDL_Renderer *r,uint32_t f,int a,int w,int h), (SDL_Renderer *,uint32_t,int,int,int), (r,f,a,w,h))
PTR_CALL(SDL_Texture *, SDL_CreateTextureFromSurface, (SDL_Renderer *r,SDL_Surface *s), (SDL_Renderer *,SDL_Surface *), (r,s))
INT_CALL(SDL_UpdateTexture, (SDL_Texture *t,const SDL_Rect *r,const void *p,int pitch), (SDL_Texture *,const SDL_Rect *,const void *,int), (t,r,p,pitch))
VOID_CALL(SDL_DestroyTexture, (SDL_Texture *t), (SDL_Texture *), (t))
INT_CALL(SDL_SetTextureBlendMode, (SDL_Texture *t,int mode), (SDL_Texture *,int), (t,mode))
INT_CALL(SDL_SetTextureColorMod, (SDL_Texture *t,uint8_t r,uint8_t g,uint8_t b), (SDL_Texture *,uint8_t,uint8_t,uint8_t), (t,r,g,b))
PTR_CALL(SDL_Surface *, SDL_CreateRGBSurface, (uint32_t f,int w,int h,int d,uint32_t r,uint32_t g,uint32_t b,uint32_t a), (uint32_t,int,int,int,uint32_t,uint32_t,uint32_t,uint32_t), (f,w,h,d,r,g,b,a))
PTR_CALL(SDL_Surface *, SDL_CreateRGBSurfaceWithFormat, (uint32_t f,int w,int h,int d,uint32_t fmt), (uint32_t,int,int,int,uint32_t), (f,w,h,d,fmt))
VOID_CALL(SDL_FreeSurface, (SDL_Surface *s), (SDL_Surface *), (s))
int SDL_MUSTLOCK(SDL_Surface *s) { return s && (s->flags & 2); }
INT_CALL(SDL_LockSurface, (SDL_Surface *s), (SDL_Surface *), (s))
VOID_CALL(SDL_UnlockSurface, (SDL_Surface *s), (SDL_Surface *), (s))
PTR_CALL(SDL_RWops *, SDL_RWFromConstMem, (const void *p,int size), (const void *,int), (p,size))
int SDL_PollEvent(SDL_Event *e) { int (*fn)(SDL_Event *) = symbol("SDL_PollEvent"); return fn ? fn(e) : 0; }
uint32_t SDL_GetTicks(void) { uint32_t (*fn)(void) = symbol("SDL_GetTicks"); return fn ? fn() : 0; }
VOID_CALL(SDL_Delay, (uint32_t ms), (uint32_t), (ms))

/* SDL_mixer stubs */
int Mix_OpenAudio(int frequency, unsigned short format, int channels, int chunksize) {
    (void)frequency; (void)format; (void)channels; (void)chunksize;
    printf("[SDL_STUB] Mix_OpenAudio()\n");
    return 0;
}

void Mix_CloseAudio(void) {
    printf("[SDL_STUB] Mix_CloseAudio()\n");
}

Mix_Chunk *Mix_LoadWAV_RW(SDL_RWops *src, int freesrc) {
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

int Mix_Pause(int channel) {
    (void)channel; return 0;
}

int Mix_Resume(int channel) {
    (void)channel; return 0;
}

int Mix_Playing(int channel) {
    (void)channel;
    return 0;
}
