/*
 * BBB 2002 SDL2 Stub Header
 * Minimal SDL2 declarations for syntax checking without SDL2 installed
 * Use: #ifdef BBB_SDL_STUB ... #include "sdl_stub.h" ... #endif
 */

#ifndef BBB_SDL_STUB_H
#define BBB_SDL_STUB_H

#include <stdint.h>
#include <stddef.h>

/* SDL version */
#define SDL_MAJOR_VERSION 2
#define SDL_MINOR_VERSION 0
#define SDL_PATCHLEVEL 22

/* Init flags */
#define SDL_INIT_VIDEO          0x00000020
#define SDL_INIT_AUDIO          0x00000010
#define SDL_INIT_TIMER          0x00000001

/* Window flags */
#define SDL_WINDOW_SHOWN        0x00000004
#define SDL_WINDOW_RESIZABLE    0x00000020
#define SDL_WINDOWPOS_CENTERED  0x2FFF0000

/* Renderer flags */
#define SDL_RENDERER_SOFTWARE 0x1
#define SDL_RENDERER_ACCELERATED    0x00000002
#define SDL_RENDERER_PRESENTVSYNC   0x00000004
typedef struct {int x,y,w,h;} SDL_Rect;

/* Pixel formats */
#define SDL_PIXELFORMAT_RGB565  0x15151002

/* Texture access */
#define SDL_TEXTUREACCESS_STREAMING 1
#define SDL_TEXTUREACCESS_STATIC 0

/* Blend modes */
#define SDL_BLENDMODE_BLEND  0x00000001

/* Event types */
#define SDL_QUIT            0x100
#define SDL_KEYDOWN         0x300
#define SDL_MOUSEBUTTONDOWN 0x401
#define SDL_MOUSEBUTTONUP   0x402
#define SDL_WINDOWEVENT     0x200

#define SDL_WINDOWEVENT_SIZE_CHANGED  5
#define SDL_WINDOWEVENT_FOCUS_LOST 13

/* Key codes */
#define SDLK_ESCAPE 0x1B

/* Audio format */
#define AUDIO_S16SYS 0x8010

/* SDL_Mixer constants */
#define MIX_MAX_VOLUME 128

/* Opaque types */
typedef struct SDL_Window SDL_Window;
typedef struct SDL_Renderer SDL_Renderer;
typedef struct SDL_Texture SDL_Texture;
typedef struct SDL_Surface SDL_Surface;
typedef struct SDL_RWops SDL_RWops;
typedef struct Mix_Music Mix_Music;
typedef struct Mix_Chunk Mix_Chunk;

/* SDL_Event union forward declaration */
typedef union SDL_Event SDL_Event;

/* SDL2 ABI, also used by the optional runtime bridge. */
typedef struct SDL_WindowEvent {
    uint32_t type, timestamp, windowID;
    uint8_t event, padding1, padding2, padding3;
    int32_t data1, data2;
} SDL_WindowEvent;
typedef struct SDL_KeyboardEvent {
    uint32_t type, timestamp, windowID;
    uint8_t state, repeat, padding2, padding3;
    struct SDL_Keysym { int32_t scancode, sym; uint16_t mod; uint32_t unused; } keysym;
} SDL_KeyboardEvent;
typedef struct SDL_MouseButtonEvent {
    uint32_t type, timestamp, windowID, which;
    uint8_t button, state, clicks, padding1;
    int32_t x, y;
} SDL_MouseButtonEvent;
union SDL_Event {
    uint32_t type;
    SDL_WindowEvent window;
    SDL_KeyboardEvent key;
    SDL_MouseButtonEvent button;
    uint8_t padding[56];
};

/* SDL surface structure */
struct SDL_Surface {
    uint32_t flags;
    void *format;
    int w, h, pitch;
    void *pixels, *userdata;
    int locked;
    void *list_blitmap;
    SDL_Rect clip_rect;
    void *map;
    int refcount;
};

/* Function declarations */

/* Initialization */
extern int SDL_Init(uint32_t flags);
extern void SDL_Quit(void);
extern const char *SDL_GetError(void);

/* Window/Renderer */
extern SDL_Window *SDL_CreateWindow(const char *title, int x, int y, int w, int h, uint32_t flags);
extern void SDL_DestroyWindow(SDL_Window *window);
extern void SDL_GetWindowSize(SDL_Window *window, int *w, int *h);
extern SDL_Renderer *SDL_CreateRenderer(SDL_Window *window, int index, uint32_t flags);
extern void SDL_DestroyRenderer(SDL_Renderer *renderer);
extern int SDL_SetRenderDrawColor(SDL_Renderer *renderer, uint8_t r, uint8_t g, uint8_t b, uint8_t a);

/* Rendering */
extern int SDL_RenderClear(SDL_Renderer *renderer);
extern int SDL_RenderPresent(SDL_Renderer *renderer);
extern int SDL_RenderCopy(SDL_Renderer *renderer, SDL_Texture *texture, const void *srcrect, const void *dstrect);

/* Textures */
extern SDL_Texture *SDL_CreateTexture(SDL_Renderer *renderer, uint32_t format, int access, int w, int h);
extern SDL_Texture *SDL_CreateTextureFromSurface(SDL_Renderer *renderer, SDL_Surface *surface);
extern int SDL_UpdateTexture(SDL_Texture *t, const SDL_Rect *r, const void *p, int pitch);
extern void SDL_DestroyTexture(SDL_Texture *texture);
extern int SDL_SetTextureBlendMode(SDL_Texture *texture, int blend_mode);
extern int SDL_SetTextureColorMod(SDL_Texture *texture, uint8_t r, uint8_t g, uint8_t b);

/* Surfaces */
extern SDL_Surface *SDL_CreateRGBSurface(uint32_t flags, int width, int height, int depth, uint32_t Rmask, uint32_t Gmask, uint32_t Bmask, uint32_t Amask);
extern SDL_Surface *SDL_CreateRGBSurfaceWithFormat(uint32_t flags, int width, int height, int depth, uint32_t format);
extern void SDL_FreeSurface(SDL_Surface *surface);
extern int SDL_MUSTLOCK(SDL_Surface *surface);
extern int SDL_LockSurface(SDL_Surface *surface);
extern void SDL_UnlockSurface(SDL_Surface *surface);

/* Events */
extern int SDL_PollEvent(SDL_Event *event);

/* Timing */
extern uint32_t SDL_GetTicks(void);
extern void SDL_Delay(uint32_t ms);

/* RWops */
extern SDL_RWops *SDL_RWFromConstMem(const void *data, int size);

/* SDL_Mixer functions */
extern int Mix_OpenAudio(int frequency, uint16_t format, int channels, int chunksize);
extern void Mix_CloseAudio(void);
extern int Mix_AllocateChannels(int num_channels);
extern int Mix_Volume(int channel, int volume);
extern int Mix_VolumeMusic(int volume);
extern Mix_Chunk *Mix_LoadWAV_RW(SDL_RWops *rw, int freesrc);
extern void Mix_FreeChunk(Mix_Chunk *chunk);
extern Mix_Music *Mix_LoadMUS(const char *path);
extern void Mix_FreeMusic(Mix_Music *music);
extern int Mix_PlayChannel(int channel, Mix_Chunk *chunk, int loops);
extern int Mix_PlayMusic(Mix_Music *music, int loops);
extern int Mix_HaltChannel(int channel);
extern int Mix_HaltMusic(void);
extern int Mix_Pause(int channel);
extern void Mix_PauseMusic(void);
extern int Mix_Resume(int channel);
extern void Mix_ResumeMusic(void);
extern int Mix_Playing(int channel);
extern const char *Mix_GetError(void);

#endif /* BBB_SDL_STUB_H */

extern void SDL_RaiseWindow(SDL_Window *w);
extern const char *SDL_GetCurrentVideoDriver(void);
