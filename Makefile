CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -std=gnu99 -Isrc
SOURCES = $(wildcard src/*.c)
ifeq ($(WINDOW),1)
SOURCES := $(filter-out src/sdl_stub.c,$(SOURCES))
endif
TARGET = bbb

# SDL2 real se disponivel; senao stub headless
SDL2_LIBS := $(shell pkg-config --libs sdl2 2>/dev/null)
ifeq ($(WINDOW),1)
ifneq ($(SDL2_LIBS),)
  CFLAGS += $(shell pkg-config --cflags sdl2)
  LDFLAGS = -lm -ldl $(SDL2_LIBS)
else
  CFLAGS += -DBBB_SDL_STUB
  LDFLAGS = -lm -ldl
endif
else
  CFLAGS += -DBBB_SDL_STUB
  LDFLAGS = -lm -ldl
endif

all: clean $(TARGET)
$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $@ $(LDFLAGS)
play: $(TARGET)
	./$(TARGET) --play 700
season: $(TARGET)
	./$(TARGET) --season 2002
test: $(TARGET)
	./$(TARGET) --selftest
clean:
	rm -f $(TARGET)
.PHONY: all play season test clean
