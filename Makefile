CC = gcc
SAN_FLAGS = -fsanitize=address,undefined
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude $(SAN_FLAGS)
LDFLAGS = $(SAN_FLAGS)

.PHONY: all test clean

all: arena_test pool_test

arena_test: src/arena.c tests/arena_test.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

pool_test: src/pool.c tests/pool_test.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test: all
	./arena_test
	./pool_test

clean:
	rm -f *.o src/*.o tests/*.o arena_test pool_test
