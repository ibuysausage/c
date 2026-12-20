CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -g

FILES = main avg guess ls name vol-area file-test

all: $(FILES)

clean:
	rm -rf $(FILES)

main: src/main.c
	$(CC) -o bin/main src/main.c $(CFLAGS)

avg: src/avg.c
	$(CC) -o bin/avg src/avg.c $(CFLAGS)

file-test: src/file-test.c
	$(CC) -o bin/file-test src/file-test.c $(CFLAGS)

guess: src/guess.c
	$(CC) -o bin/guess src/guess.c $(CFLAGS)

ls: src/ls.c
	$(CC) -o bin/ls src/ls.c $(CFLAGS)

name: src/name.c
	$(CC) -o bin/name src/name.c $(CFLAGS)

vol-area: src/vol-area.c
	$(CC) -o bin/vol-area src/vol-area.c $(CFLAGS)
