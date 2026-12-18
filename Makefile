CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -g

RAYLIB ?= ./raylib-6.2/src/

FILES = main avg guess ls name vol-area triangle file-test

all: $(FILES)

clean:
	rm -rf $(FILES)

main: main.c
	$(CC) -o main main.c $(CFLAGS)

avg: avg.c
	$(CC) -o avg avg.c $(CFLAGS)

fopen-ex: file-test.c
	$(CC) -o fopen-ex file-test.c $(CFLAGS)

guess: guess.c
	$(CC) -o guess guess.c $(CFLAGS)

ls: ls.c
	$(CC) -o ls ls.c $(CFLAGS)

name: name.c
	$(CC) -o name name.c $(CFLAGS)

vol-area: vol-area.c
	$(CC) -o vol-area vol-area.c $(CFLAGS)

triangle: triangle.c
	$(CC) -o triangle triangle.c $(CFLAGS) -I $(RAYLIB) -L $(RAYLIB) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
