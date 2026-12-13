CC ?= gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -O2 -Iinclude
LDFLAGS := -lm

.PHONY: all test clean

all: build/cannon

build/cannon: src/cannon_sim.c src/main.c include/cannon_sim.h
	@mkdir -p build
	$(CC) $(CFLAGS) src/cannon_sim.c src/main.c -o $@ $(LDFLAGS)

build/test_cannon: src/cannon_sim.c tests/test_cannon.c include/cannon_sim.h
	@mkdir -p build
	$(CC) $(CFLAGS) src/cannon_sim.c tests/test_cannon.c -o $@ $(LDFLAGS)

test: build/test_cannon
	./build/test_cannon

clean:
	rm -rf build
