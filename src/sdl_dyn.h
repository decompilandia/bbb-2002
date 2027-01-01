/*
 * BBB 2002 SDL2 Dynamic Loading Header
 * Runtime SDL2 loading via dlopen - allows fallback when SDL2 unavailable
 */

#ifndef BBB_SDL_DYN_H
#define BBB_SDL_DYN_H

#include <stdint.h>
#include <stdbool.h>

/* SDL2 library name */
#define SDL_DYN_WIDTH 640
#define SDL_DYN_HEIGHT 480
#ifdef BBB_SDL_STUB
#define SDL2_LIBNAME "libSDL2-2.0.so.0"

/* SDL constants we need */
#define SDL_INIT_VIDEO          0x00000020
#define SDL_INIT_AUDIO          0x00000010
#define SDL_INIT_TIMER          0x00000001
#define SDL_INIT_EVENTS         0x00004000

#define SDL_WINDOW_SHOWN        0x00000004
#define SDL_WINDOW_RESIZABLE    0x00000020
#define SDL_WINDOWPOS_CENTERED  0x2FFF0000

#define SDL_RENDERER_ACCELERATED    0x00000002
#define SDL_RENDERER_PRESENTVSYNC   0x00000004

#define SDL_QUIT               0x100
#define SDL_KEYDOWN            0x300
#define SDL_KEYUP              0x301
#define SDL_MOUSEBUTTONDOWN    0x401
#define SDL_MOUSEBUTTONUP      0x402
#define SDL_WINDOWEVENT        0x200

#define SDL_WINDOWEVENT_SIZE_CHANGED  5

#define SDLK_ESCAPE            0x1B
#define SDLK_RETURN            0x0D
#define SDLK_SPACE             0x20

#define SDL_PIXELFORMAT_RGB565  0x36314724
#define SDL_TEXTUREACCESS_STREAMING 1

/* Opaque SDL types */
typedef struct SDL_Window SDL_Window;
typedef struct SDL_Renderer SDL_Renderer;
typedef struct SDL_Texture SDL_Texture;
typedef struct SDL_Surface SDL_Surface;

/* SDL Rect */
typedef struct SDL_Rect {
    int x, y, w, h;
} SDL_Rect;

/* SDL Event structures */
typedef struct SDL_Keysym {
    int scancode;
    int sym;
    int mod;
    uint32_t unused;
} SDL_Keysym;

typedef struct SDL_KeyboardEvent {
    uint32_t type;
    uint32_t timestamp;
    uint32_t windowID;
    uint8_t state;
    uint8_t repeat;
    uint8_t padding2;
    uint8_t padding3;
    SDL_Keysym keysym;
} SDL_KeyboardEvent;

typedef struct SDL_MouseButtonEvent {
    uint32_t type;
    uint32_t timestamp;
    uint32_t windowID;
    uint8_t which;
    uint8_t button;
    uint8_t state;
    uint8_t clicks;
    int x;
    int y;
} SDL_MouseButtonEvent;

typedef struct SDL_WindowEvent {
    uint32_t type;
    uint32_t timestamp;
    uint32_t windowID;
    uint8_t event;
    uint8_t padding1;
    uint8_t padding2;
    uint8_t padding3;
    int data1;
    int data2;
} SDL_WindowEvent;

typedef union SDL_Event {
    uint32_t type;
    SDL_KeyboardEvent key;
    SDL_MouseButtonEvent button;
    SDL_WindowEvent window;
} SDL_Event;

#endif /* BBB_SDL_STUB types */
#ifndef BBB_SDL_STUB
#include <SDL2/SDL.h>
#endif
/* Function pointer types */
typedef int (*SDL_Init_t)(uint32_t flags);
typedef void (*SDL_Quit_t)(void);
typedef const char *(*SDL_GetError_t)(void);

typedef SDL_Window *(*SDL_CreateWindow_t)(const char *title, int x, int y, int w, int h, uint32_t flags);
typedef void (*SDL_DestroyWindow_t)(SDL_Window *window);
typedef SDL_Renderer *(*SDL_CreateRenderer_t)(SDL_Window *window, int index, uint32_t flags);
typedef void (*SDL_DestroyRenderer_t)(SDL_Renderer *renderer);

typedef int (*SDL_RenderClear_t)(SDL_Renderer *renderer);
typedef int (*SDL_RenderPresent_t)(SDL_Renderer *renderer);
typedef int (*SDL_RenderCopy_t)(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *srcrect, const SDL_Rect *dstrect);

typedef SDL_Texture *(*SDL_CreateTexture_t)(SDL_Renderer *renderer, uint32_t format, int access, int w, int h);
typedef void (*SDL_DestroyTexture_t)(SDL_Texture *texture);
typedef int (*SDL_UpdateTexture_t)(SDL_Texture *texture, const SDL_Rect *rect, const void *pixels, int pitch);

typedef int (*SDL_PollEvent_t)(SDL_Event *event);
typedef uint32_t (*SDL_GetTicks_t)(void);
typedef void (*SDL_Delay_t)(uint32_t ms);

typedef void (*SDL_free_t)(void *ptr);

/* Dynamic function table */
typedef struct {
    /* Core */
    SDL_Init_t Init;
    SDL_Quit_t Quit;
    SDL_GetError_t GetError;
    SDL_free_t free;
    
    /* Window/Renderer */
    SDL_CreateWindow_t CreateWindow;
    SDL_DestroyWindow_t DestroyWindow;
    SDL_CreateRenderer_t CreateRenderer;
    SDL_DestroyRenderer_t DestroyRenderer;
    
    /* Rendering */
    SDL_RenderClear_t RenderClear;
    SDL_RenderPresent_t RenderPresent;
    SDL_RenderCopy_t RenderCopy;
    
    /* Textures */
    SDL_CreateTexture_t CreateTexture;
    SDL_DestroyTexture_t DestroyTexture;
    SDL_UpdateTexture_t UpdateTexture;
    
    /* Events */
    SDL_PollEvent_t PollEvent;
    
    /* Timing */
    SDL_GetTicks_t GetTicks;
    SDL_Delay_t Delay;
    
    /* Availability flag */
    bool available;
} SDL_DynAPI;

/* Initialize dynamic loading */
bool sdl_dyn_init(bool window_mode);

/* Shutdown and unload */
void sdl_dyn_shutdown(void);

/* Get function table */
const SDL_DynAPI *sdl_dyn_get(void);

/* Check if SDL2 is available */
bool sdl_dyn_available(void);

/* Get last error message */
const char *sdl_dyn_last_error(void);

/* Audio is independent of the old framebuffer bridge and of SDL headers.
 * Opens signed little-endian 16-bit mono at the original 22050 Hz. SDL2
 * performs device conversion internally; no SDL_mixer is loaded or linked. */
bool sdl_dyn_audio_open(void (*callback)(void *, uint8_t *, int), void *userdata);
void sdl_dyn_audio_close(void);
void sdl_dyn_audio_lock(void);
void sdl_dyn_audio_unlock(void);
void sdl_dyn_audio_pause(bool paused);
const char *sdl_dyn_audio_error(void);

#endif /* BBB_SDL_DYN_H */
