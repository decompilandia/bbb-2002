# BBB 2002 SDL2 Port - CMakeLists.txt
# Build configuration for cross-platform SDL2 build including Android

cmake_minimum_required(VERSION 3.10)
project(bbb2002 LANGUAGES C)

# Version info
set(VERSION_MAJOR 0)
set(VERSION_MINOR 1)
set(VERSION_PATCH 0)
set(VERSION "${VERSION_MAJOR}.${VERSION_MINOR}.${VERSION_PATCH}")

# C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -g -O0 -DDEBUG")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -O2 -DNDEBUG")

# Source files (excluding main.c for library)
set(LIB_SOURCES
    src/dat.c
    src/font.c
    src/fsm.c
    src/game.c
    src/graph.c
    src/interf.c
    src/input.c
    src/menu.c
    src/needs.c
    src/object.c
    src/save.c
    src/sound.c
)

# Header files
set(LIB_HEADERS
    src/dat.h
    src/font.h
    src/fsm.h
    src/game.h
    src/graph.h
    src/interf.h
    src/input.h
    src/menu.h
    src/needs.h
    src/object.h
    src/save.h
    src/sound.h
)

# Find SDL2
find_package(SDL2 QUIET)
find_package(SDL2_mixer QUIET)

if(SDL2_FOUND AND SDL2_mixer_FOUND)
    message(STATUS "SDL2 found: ${SDL2_INCLUDE_DIRS}")
    message(STATUS "SDL2_mixer found: ${SDL2_MIXER_INCLUDE_DIRS}")
    set(SDL2_AVAILABLE 1)
else()
    # Try pkg-config fallback
    find_package(PkgConfig QUIET)
    if(PKG_CONFIG_FOUND)
        pkg_check_modules(SDL2_PKG sdl2)
        pkg_check_modules(SDL2_MIXER_PKG SDL2_mixer)
        
        if(SDL2_PKG_FOUND AND SDL2_MIXER_PKG_FOUND)
            set(SDL2_INCLUDE_DIRS ${SDL2_PKG_INCLUDE_DIRS})
            set(SDL2_LIBRARIES ${SDL2_PKG_LIBRARIES} ${SDL2_MIXER_PKG_LIBRARIES})
            set(SDL2_LINK_DIRS ${SDL2_PKG_LIBRARY_DIRS})
            set(SDL2_AVAILABLE 1)
            message(STATUS "SDL2 found via pkg-config")
        endif()
    endif()
endif()

# Create game library
add_library(bbb2002_lib STATIC ${LIB_SOURCES} ${LIB_HEADERS})

target_include_directories(bbb2002_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

if(DEFINED SDL2_AVAILABLE)
    target_include_directories(bbb2002_lib PUBLIC ${SDL2_INCLUDE_DIRS})
    target_compile_definitions(bbb2002_lib PUBLIC SDL2_AVAILABLE=1)
else()
    message(WARNING "SDL2 not found - building with stub mode")
    target_compile_definitions(bbb2002_lib PUBLIC BBB_SDL_STUB)
    list(APPEND LIB_SOURCES src/sdl_stub.c)
endif()

# Check if this is an Android build
if(ANDROID)
    message(STATUS "Building for Android")
    
    # SDL2 Android sources (when bundled)
    option(SDL2_BUILD_SHARED "Build SDL2 as shared library" ON)
    
    # Game library for Android
    add_library(bbb2002 SHARED ${LIB_SOURCES} ${LIB_HEADERS})
    target_include_directories(bbb2002 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_compile_definitions(bbb2002 PUBLIC ANDROID SDL2_AVAILABLE=1)
    
    # Link Android libraries
    find_library(LOG_LIB log)
    find_library(ANDROID_LIB android)
    find_library(GLESV2_LIB GLESv2)
    find_library(OPENSLES_LIB OpenSLES)
    
    target_link_libraries(bbb2002 ${LOG_LIB} ${ANDROID_LIB} ${GLESV2_LIB} ${OPENSLES_LIB})
    
    # SDL2 library (typically provided by Gradle build)
    # If SDL2 is not available as prebuilt, we need to build it
    if(NOT TARGET SDL2::SDL2)
        message(STATUS "SDL2 not found as target - assuming Gradle provides it")
    endif()
    
else()
    # Desktop build
    
    # Main executable
    if(DEFINED SDL2_AVAILABLE)
        add_executable(bbb2002 src/main.c)
        target_include_directories(bbb2002 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
        target_compile_definitions(bbb2002 PUBLIC SDL2_AVAILABLE=1)
        
        if(DEFINED SDL2_INCLUDE_DIRS)
            target_include_directories(bbb2002 PRIVATE ${SDL2_INCLUDE_DIRS})
        endif()
        
        if(DEFINED SDL2_LIBRARIES)
            target_link_libraries(bbb2002 bbb2002_lib ${SDL2_LIBRARIES})
            if(DEFINED SDL2_LINK_DIRS)
                link_directories(${SDL2_LINK_DIRS})
            endif()
        else()
            target_link_libraries(bbb2002 bbb2002_lib SDL2::SDL2 SDL2::Mixer)
        endif()
        
        target_link_libraries(bbb2002 m)
    else()
        # Headless stub build
        add_executable(bbb2002 src/main.c src/sdl_stub.c)
        target_include_directories(bbb2002 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
        target_compile_definitions(bbb2002 PUBLIC BBB_SDL_STUB)
        target_link_libraries(bbb2002 m)
    endif()
endif()

# Installation rules (non-Android)
if(NOT ANDROID)
    install(TARGETS bbb2002 RUNTIME DESTINATION bin)
    install(TARGETS bbb2002_lib ARCHIVE DESTINATION lib)
    install(DIRECTORY src/ DESTINATION include/bbb2002 FILES_MATCHING PATTERN "*.h")
endif()

# Test targets
option(BUILD_TESTS "Build test programs" OFF)
if(BUILD_TESTS)
    add_executable(test_dat tools/test_dat.c src/dat.c)
    target_include_directories(test_dat PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    
    add_executable(test_save tools/test_save.c src/save.c)
    target_include_directories(test_save PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
endif()

# Package configuration
set(CPACK_PACKAGE_NAME "bbb2002")
set(CPACK_PACKAGE_VERSION ${VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "BBB 2002 - Big Brother Brasil Game SDL2 Port")
set(CPACK_PACKAGE_VENDOR "Reverse Engineering Project")
set(CPACK_PACKAGE_CONTACT "palhaco@cosquinha.dev")

include(CPack)

# Print configuration summary
message(STATUS "")
message(STATUS "BBB 2002 SDL2 Port - Configuration Summary")
message(STATUS "==========================================")
message(STATUS "Version: ${VERSION}")
message(STATUS "Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "SDL2 available: ${SDL2_AVAILABLE}")
message(STATUS "Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "==========================================")
