# Entrega: Android Build + Integração Touch

## Onde colar
- `android/AndroidManifest.xml` (novo arquivo)
- `android/build.gradle` (novo arquivo)
- `android/jni/Android.mk` (novo arquivo)
- `android/jni/Application.mk` (novo arquivo)
- `src/main.c` — substitua o `main()` existente pelo trecho de **integração** (≤10 linhas) indicado abaixo

---

## android/AndroidManifest.xml
```xml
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
```

---

## android/build.gradle
```gradle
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
        jni.srcDirs = [] // desabilita ndk-build automático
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
```

---

## android/jni/Android.mk
```makefile
LOCAL_PATH := $(call my-dir)

# SDL2 pré-compilado (ajuste o caminho se necessário)
include $(CLEAR_VARS)
LOCAL_MODULE := SDL2
LOCAL_SRC_FILES := $(LOCAL_PATH)/../../../deps/SDL2/prebuilt/$(TARGET_ARCH_ABI)/libSDL2.so
include $(PREBUILT_SHARED_LIBRARY)

# Biblioteca do jogo
include $(CLEAR_VARS)
LOCAL_MODULE := bbb2002
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../../src $(LOCAL_PATH)/../../../deps/SDL2/include
LOCAL_SRC_FILES := \
    ../../../src/dat.c \
    ../../../src/font.c \
    ../../../src/fsm.c \
    ../../../src/game.c \
    ../../../src/graph.c \
    ../../../src/interf.c \
    ../../../src/input.c \
    ../../../src/menu.c \
    ../../../src/needs.c \
    ../../../src/object.c \
    ../../../src/save.c \
    ../../../src/sound.c
LOCAL_CFLAGS := -std=c11 -DBBB_SDL_STUB=0 -D__ANDROID__ -O2 -Wall -Wextra
LOCAL_LDLIBS := -llog -landroid -lEGL -lGLESv2
LOCAL_SHARED_LIBRARIES := SDL2
include $(BUILD_SHARED_LIBRARY)
```

---

## android/jni/Application.mk
```makefile
APP_ABI := armeabi-v7a arm64-v8a x86 x86_64
APP_PLATFORM := android-16
APP_STL := c++_static
APP_CPPFLAGS := -std=c++11
APP_OPTIM := release
```

---

## Integração em `src/main.c` (≤10 linhas)
Substitua o `main()` atual por:
```c
#ifdef __ANDROID__
#include <SDL2/SDL_main.h>
#endif

int main(int argc, char *argv[]) {
    (void)argc; (void)argv;
    if (!input_init()) return 1;
    /* game loop aqui */
    input_shutdown();
    return 0;
}
```
*Nota:* `SDL_main.h` redireciona `main` para `SDL_main` no Android; o stub `Android_JNI_SetActivity` **não** é necessário — o `SDLActivity` Java já faz a ponte.

---

## Observações de correção (baseado nos headers atuais)
- `input.h` já declara `input_touch_down/move/up`, `input_touch_coords_from_normalized`, `input_keycode_from_sdl`, `input_set_touch_emulates_mouse` — **não** redeclare.
- `BBB_SDL_STUB=0` no Android (usa SDL2 real); no desktop headless continua `=1`.
- Permissões: apenas `WAKE_LOCK` (necessário para manter tela acesa em jogo landscape).
- `SDLActivity` cuida do ciclo de vida, surface EGL e encaminha eventos de toque/teclado para a fila SDL → `input_pump_events()` consome.
- O `Android.mk` acima assume SDL2 pré-compilado em `deps/SDL2/prebuilt/<abi>/libSDL2.so`. Se preferir compilar SDL2 junto, substitua pelo `Android.mk` do SDL2 (fora do escopo pedido).