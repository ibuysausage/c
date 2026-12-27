CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -g

FILES = main avg guess ls name vol-area file-test fork

.PHONY: clean

all: $(FILES)

clean:
	rm -rf $(FILES)

main: src/main.c
	$(CC) -o $@ $^ $(CFLAGS)

avg: src/avg.c
	$(CC) -o $@ $^ $(CFLAGS)

file-test: src/file-test.c
	$(CC) -o $@ $^ $(CFLAGS)

guess: src/guess.c
	$(CC) -o $@ $^ $(CFLAGS)

ls: src/ls.c
	$(CC) -o $@ $^ $(CFLAGS)

name: src/name.c
	$(CC) -o $@ $^ $(CFLAGS)

vol-area: src/vol-area.c
	$(CC) -o $@ $^ $(CFLAGS)

fork: src/fork.c
	$(CC) -o $@ $^ $(CFLAGS)
