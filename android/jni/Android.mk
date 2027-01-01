LOCAL_PATH := $(call my-dir)

# SDL2 pre-compilado: colocar libSDL2.so em deps/SDL2/prebuilt/<abi>/
# e os headers em deps/SDL2/include/ (fora do repo; ver analysis/f16/android-build.md).
include $(CLEAR_VARS)
LOCAL_MODULE := SDL2
LOCAL_SRC_FILES := $(LOCAL_PATH)/../../../deps/SDL2/prebuilt/$(TARGET_ARCH_ABI)/libSDL2.so
include $(PREBUILT_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := bbb2002
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../../src $(LOCAL_PATH)/../../../deps/SDL2/include
LOCAL_SRC_FILES := $(wildcard $(LOCAL_PATH)/../../../src/*.c)
LOCAL_CFLAGS := -std=gnu99 -D__ANDROID__ -O2 -Wall -Wextra
LOCAL_LDLIBS := -llog -landroid -lEGL -lGLESv2 -lm -ldl
LOCAL_SHARED_LIBRARIES := SDL2
include $(BUILD_SHARED_LIBRARY)
