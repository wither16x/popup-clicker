PLATFORM ?= linux

ifeq ($(PLATFORM),linux)
CC := gcc
LD := gcc
BUILD := build
BIN := PopUpClicker
PLAT_CFLAGS := $(shell pkg-config --cflags raylib)
LDFLAGS := -fuse-ld=lld
LDLIBS := $(shell pkg-config --libs raylib) -lm -lGL -lX11
endif

ifeq ($(PLATFORM),windows)
RAYLIB_WIN := raylib/src
CC := x86_64-w64-mingw32-gcc
LD := x86_64-w64-mingw32-gcc
BUILD := build-windows
BIN := PopUpClicker.exe
PLAT_CFLAGS := -I$(RAYLIB_WIN)
LDFLAGS := -L$(RAYLIB_WIN) -static -static-libgcc -static-libstdc++ -mwindows
LDLIBS := -lraylib -lopengl32 -lgdi32 -lwinmm
endif

CFLAGS := -std=c23 \
    -Wall -Wextra \
    -O2 \
    -I include $(PLAT_CFLAGS)

SRC := $(shell find src -name '*.c')
OBJ := $(patsubst src/%.c,$(BUILD)/%.c.o,$(SRC))

all: $(BIN)

$(BIN): $(OBJ)
	$(LD) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD)/%.c.o: src/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

pkg: $(BIN)
	cp -v -r assets package/
	cp -v LICENSE LICENSE-ASSETS package/
	cp -v README.md package/
	cp -v $(BIN) package/
	zip -r popup_clicker_$(PLATFORM).zip $(BIN) assets LICENSE LICENSE-ASSETS README.md

clean:
	rm -rf build build-windows PopUpClicker PopUpClicker.exe

.PHONY: all clean pkg