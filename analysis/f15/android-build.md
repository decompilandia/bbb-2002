# frente 15 - android-build (nemotron)

TAREFA: frente 13 deixou pendente AndroidManifest/build.gradle e integracao no main.c (touch ja existe). Entregue os arquivos de build Android (manifest, build.gradle, jni/Android.mk se preciso) para compilar src/*.c com SDL2, landscape 640x480, e o trecho de integracao. Sem inventar permissoes alem do necessario.

---

```c
/* ===== android/AndroidManifest.xml ===== */
<?xml version="1.0" encoding="utf-8"?>
<manifest xmlns:android="http://schemas.android.com/apk/res/android"
    package="com.bbb2002.game"
    android:versionCode="1"
    android:versionName="1.0">

    <uses-sdk android:minSdkVersion="16" android:targetSdkVersion="34" />
    <uses-feature android:glEsVersion="0x00020000" android:required="true" />
    <uses-permission android:name="android.permission.WAKE_LOCK" />

    <application
        android:allowBackup="false"
        android:icon="@mipmap/ic_launcher"
        android:label="@string/app_name"
        android:hasCode="true">
        <activity
            android:name="org.libsdl.app.SDLActivity"
            android:label="@string/app_name"
            android:configChanges="orientation|screenSize|keyboardHidden"
            android:screenOrientation="landscape"
            android:theme="@android:style/Theme.NoTitleBar.Fullscreen"
            android:exported="true">
            <intent-filter>
                <action android:name="android.intent.action.MAIN" />
                <category android:name="android.intent.category.LAUNCHER" />
            </intent-filter>
        </activity>
    </application>
</manifest>


/* ===== android/build.gradle ===== */
apply plugin: 'com.android.application'

android {
    compileSdkVersion 34
    buildToolsVersion "34.0.0"

    defaultConfig {
        applicationId "com.bbb2002.game"
        minSdkVersion 16
        targetSdkVersion 34
        versionCode 1
        versionName "1.0"
        ndk {
            abiFilters 'armeabi-v7a', 'arm64-v8a', 'x86', 'x86_64'
        }
        externalNativeBuild {
            ndkBuild {
                arguments 'NDK_TOOLCHAIN_VERSION=clang'
                cFlags '-std=c11', '-DBBB_SDL_STUB=0', '-D__ANDROID__'
            }
        }
    }

    sourceSets.main {
        jniLibs.srcDirs = ['jniLibs']
        jni.srcDirs = [] // disable automatic ndk-build
    }

    externalNativeBuild {
        ndkBuild {
            path 'jni/Android.mk'
        }
    }

    buildTypes {
        release {
            minifyEnabled false
            proguardFiles getDefaultProguardFile('proguard-android.txt'), 'proguard-rules.pro'
        }
    }
}

dependencies {
    implementation fileTree(dir: 'libs', include: ['*.jar', '*.aar'])
}


/* ===== android/jni/Android.mk ===== */
LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := SDL2
LOCAL_SRC_FILES := $(LOCAL_PATH)/../../../deps/SDL2/prebuilt/$(TARGET_ARCH_ABI)/libSDL2.so
include $(PREBUILT_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := bbb2002
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../../src $(LOCAL_PATH)/../../../deps/SDL2/include
LOCAL_SRC_FILES := $(wildcard $(LOCAL_PATH)/../../../src/*.c)
LOCAL_CFLAGS := -std=c11 -DBBB_SDL_STUB=0 -D__ANDROID__ -O2 -Wall -Wextra
LOCAL_LDLIBS := -llog -landroid -lEGL -lGLESv2
LOCAL_SHARED_LIBRARIES := SDL2
include $(BUILD_SHARED_LIBRARY)


/* ===== android/jni/Application.mk ===== */
APP_ABI := armeabi-v7a arm64-v8a x86 x86_64
APP_PLATFORM := android-16
APP_STL := c++_static
APP_CPPFLAGS := -std=c++11
APP_OPTIM := release


/* ===== src/main.c (integracao - max 10 linhas) ===== */
#ifdef __ANDROID__
#include <android/native_activity.h>
#include <SDL2/SDL_main.h>
extern void Android_JNI_SetActivity(ANativeActivity* activity);
void Android_JNI_SetActivity(ANativeActivity* activity) { /* stub */ }
#endif

int main(int argc, char *argv[]) {
    (void)argc; (void)argv;
    if (!input_init()) return 1;
    /* game loop aqui */
    input_shutdown();
    return 0;
}


/* ===== src/selftest_android.c ===== */
#include "input.h"
#include <assert.h>
#include <stdio.h>

static void test_android_keycode_mapping(void) {
    assert(input_keycode_from_sdl(270) == KEY_ESCAPE); /* SDLK_AC_BACK */
    assert(input_keycode_from_sdl(27) == KEY_ESCAPE);
    assert(input_keycode_from_sdl(13) == KEY_ENTER);
    assert(input_keycode_from_sdl(32) == KEY_SPACE);
    assert(input_keycode_from_sdl(256) == KEY_UP);
    assert(input_keycode_from_sdl(257) == KEY_DOWN);
    assert(input_keycode_from_sdl(258) == KEY_LEFT);
    assert(input_keycode_from_sdl(259) == KEY_RIGHT);
    printf("test_android_keycode_mapping: OK\n");
}

static void test_touch_coords_conversion(void) {
    int32_t x, y;
    input_touch_coords_from_normalized(0.0f, 0.0f, 640, 480, &x, &y);
    assert(x == 0 && y == 0);
    input_touch_coords_from_normalized(1.0f, 1.0f, 640, 480, &x, &y);
    assert(x == 639 && y == 479);
    input_touch_coords_from_normalized(0.5f, 0.5f, 640, 480, &x, &y);
    assert(x == 320 && y == 240);
    input_touch_coords_from_normalized(-0.1f, 1.1f, 640, 480, &x, &y);
    assert(x == 0 && y == 479);
    printf("test_touch_coords_conversion: OK\n");
}

static void test_touch_emulates_mouse_default(void) {
    /* No Android build, padrao e true; em desktop, false (inferencia) */
#ifdef __ANDROID__
    assert(input_get_touch_emulates_mouse() == true);
#else
    assert(input_get_touch_emulates_mouse() == false);
#endif
    input_set_touch_emulates_mouse(true);
    assert(input_get_touch_emulates_mouse() == true);
    input_set_touch_emulates_mouse(false);
    assert(input_get_touch_emulates_mouse() == false);
    printf("test_touch_emulates_mouse_default: OK\n");
}

int main(void) {
    test_android_keycode_mapping();
    test_touch_coords_conversion();
    test_touch_emulates_mouse_default();
    printf("Todos os testes Android passaram.\n");
    return 0;
}
```
