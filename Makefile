CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -std=gnu99 -Isrc
SOURCES = $(wildcard src/*.c)
TARGET = bbb

# Default: SDL2 runtime bridge (no development headers needed), plus headless CLI.
# WINDOW=1 prefers system SDL2 headers when available, otherwise uses the bridge.
SDL2_LIBS := $(shell pkg-config --libs sdl2 2>/dev/null)
ifeq ($(WINDOW),1)
ifneq ($(SDL2_LIBS),)
  SOURCES := $(filter-out src/sdl_stub.c,$(SOURCES))
  CFLAGS += $(shell pkg-config --cflags sdl2)
  LDFLAGS = -lm -ldl $(SDL2_LIBS) $(shell pkg-config --libs SDL2_mixer 2>/dev/null)
else
  CFLAGS += -DBBB_SDL_STUB
  LDFLAGS = -lm -ldl
endif
else
  CFLAGS += -DBBB_SDL_STUB
  LDFLAGS = -lm -ldl
endif

all: $(TARGET)
# Rebuild on mode switches too; do not race clean against compilation with -j.
$(TARGET): $(SOURCES) $(wildcard src/*.h) Makefile FORCE
	$(CC) $(CFLAGS) $(SOURCES) -o $@ $(LDFLAGS)
play: $(TARGET)
	./$(TARGET) --play 700
season: $(TARGET)
	./$(TARGET) --season 2002
test: $(TARGET)
	./$(TARGET) --selftest
	./$(TARGET) --play 100
	./$(TARGET) --season 2002
portmaster-package: $(TARGET)
	sh tools/package-portmaster.sh
portmaster-test: $(TARGET)
	sh tools/test-portmaster.sh
visual-test:
	$(CC) $(CFLAGS) $(filter-out src/main.c,$(SOURCES)) tools/visual_check.c -o /tmp/bbb-visual-check $(LDFLAGS)
	/tmp/bbb-visual-check
window-test:
	$(CC) $(CFLAGS) $(filter-out src/main.c,$(SOURCES)) tools/window_check.c -o /tmp/bbb-window-check $(LDFLAGS)
	/tmp/bbb-window-check
clean:
	rm -f $(TARGET)
FORCE:
.PHONY: all play season test portmaster-package portmaster-test visual-test window-test clean FORCE
