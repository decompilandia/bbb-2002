# BBB 2002 SDL2 Port - Android.mk
# Build configuration for Android NDK

LOCAL_PATH := $(call my-dir)

# Main game library
include $(CLEAR_VARS)

LOCAL_MODULE := bbb2002

LOCAL_C_INCLUDES := $(LOCAL_PATH)/src \
                    $(LOCAL_PATH)/$(SDL2_PATH)/include \
                    $(LOCAL_PATH)/$(SDL2_MIXER_PATH)/include

LOCAL_SRC_FILES := \
    src/dat.c \
    src/font.c \
    src/fsm.c \
    src/game.c \
    src/graph.c \
    src/interf.c \
    src/input.c \
    src/menu.c \
    src/needs.c \
    src/object.c \
    src/save.c \
    src/sound.c

# SDL2 sources (when bundling)
ifdef SDL2_PATH
LOCAL_SRC_FILES += \
    $(SDL2_PATH)/src/SDL.c \
    $(SDL2_PATH)/src/video/SDL_video.c \
    $(SDL2_PATH)/src/video/android/SDL_androidvideo.c \
    $(SDL2_PATH)/src/audio/SDL_audio.c \
    $(SDL2_PATH)/src/audio/android/SDL_androidaudio.c \
    $(SDL2_PATH)/src/events/SDL_events.c \
    $(SDL2_PATH)/src/render/SDL_render.c \
    $(SDL2_PATH)/src/render/opengles2/SDL_render_gles2.c \
    $(SDL2_PATH)/src/core/android/SDL_android.c
endif

LOCAL_CFLAGS := -Wall -Wextra -std=c99 -DANDROID -DSDL2_AVAILABLE=1

LOCAL_LDLIBS := -llog -landroid -lGLESv2 -lOpenSLES

ifdef SDL2_STATIC_LIBS
LOCAL_STATIC_LIBRARIES := SDL2 SDL2_mixer
else
LOCAL_SHARED_LIBRARIES := SDL2 SDL2_mixer
endif

include $(BUILD_SHARED_LIBRARY)

# Application wrapper
include $(CLEAR_VARS)

LOCAL_MODULE := main

LOCAL_SRC_FILES := src/main.c

LOCAL_C_INCLUDES := $(LOCAL_PATH)/src \
                    $(LOCAL_PATH)/$(SDL2_PATH)/include

LOCAL_CFLAGS := -Wall -Wextra -std=c99 -DANDROID -DSDL2_AVAILABLE=1

LOCAL_SHARED_LIBRARIES := bbb2002 SDL2 SDL2_mixer

LOCAL_LDLIBS := -llog -landroid -lGLESv2 -lOpenSLES

include $(BUILD_SHARED_LIBRARY)

$(call import-module,SDL2)
$(call import-module,SDL2_mixer)
