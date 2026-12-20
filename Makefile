MAKEFLAGS += --no-print-directory

SRC := $(shell find src -name '*.c')
OBJ := $(patsubst src/%.c,build/%.o,$(SRC))

all: PopUpClicker

PopUpClicker: $(OBJ)
	gcc -o $@ $^ -lraylib -lm -lGL -lX11

build/%.o: src/%.c
	@mkdir -p $(@D)
	gcc -std=c23 -Wall -Wextra -Iinclude -c -o $@ $<

clean:
	rm -rf PopUpClicker build

.PHONY: all clean