# BBB 2002 SDL2 Port Makefile
# Compiles with gcc -fsyntax-only or full build if SDL2 present

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Isrc
LDFLAGS = -lm

# SDL2 detection
SDL2_CFLAGS := $(shell pkg-config --cflags sdl2 SDL2_mixer 2>/dev/null || echo "-DSDL2_AVAILABLE=0")
SDL2_LIBS := $(shell pkg-config --libs sdl2 SDL2_mixer 2>/dev/null || echo "")

ifneq ($(SDL2_LIBS),)
    CFLAGS += $(SDL2_CFLAGS) -DSDL2_AVAILABLE=1
    LDFLAGS += $(SDL2_LIBS)
else
    CFLAGS += -DSDL2_AVAILABLE=0
    $(warning SDL2 not found - syntax-only mode)
endif

SRCDIR = src
OBJDIR = obj
BINDIR = .

SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))
TARGET = $(BINDIR)/bbb2002

.PHONY: all clean syntax

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) $(TARGET)

# Syntax-only mode (works without SDL2)
syntax: CFLAGS += -fsyntax-only
syntax: $(SOURCES)
	@for src in $(SOURCES); do \
		echo "Checking $$src"; \
		$(CC) $(CFLAGS) $$src || exit 1; \
	done
	@echo "Syntax check passed"
