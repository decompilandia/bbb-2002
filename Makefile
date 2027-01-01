CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -std=gnu99 -Isrc
SOURCES = $(wildcard src/*.c)
ifeq ($(WINDOW),1)
SOURCES := $(filter-out src/sdl_stub.c,$(SOURCES))
endif
TARGET = bbb

# make: stub headless. make WINDOW=1: exige SDL2 real.
SDL2_LIBS := $(shell pkg-config --libs sdl2 2>/dev/null)
ifeq ($(WINDOW),1)
ifneq ($(SDL2_LIBS),)
  CFLAGS += $(shell pkg-config --cflags sdl2)
  LDFLAGS = -lm -ldl $(SDL2_LIBS)
else
  $(error SDL2 nao encontrado. Instale libsdl2-dev e pkg-config para make WINDOW=1)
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
visual-test:
	$(CC) $(CFLAGS) $(filter-out src/main.c,$(SOURCES)) tools/visual_check.c -o /tmp/bbb-visual-check $(LDFLAGS)
	/tmp/bbb-visual-check
clean:
	rm -f $(TARGET)
FORCE:
.PHONY: all play season test visual-test clean FORCE
