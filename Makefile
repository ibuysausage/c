CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -g

RAYLIB ?= ./raylib-6.2/src/

FILES = main avg guess ls name vol-area gui-guess triangle

all: $(FILES)

clean:
	rm -rf $(FILES)

main: main.c
	$(CC) -o main main.c $(CFLAGS)

avg: avg.c
	$(CC) -o avg avg.c $(CFLAGS)

guess: guessing/guess.c
	$(CC) -o guess guessing/guess.c $(CFLAGS)

ls: ls.c
	$(CC) -o ls ls.c $(CFLAGS)

name: name.c
	$(CC) -o name name.c $(CFLAGS)

vol-area: vol-area.c
	$(CC) -o vol-area vol-area.c $(CFLAGS)

gui-guess: guessing/gui-guess.c
	$(CC) -o gui-guess guessing/gui-guess.c guessing/functions.c $(CFLAGS) -I $(RAYLIB) -L $(RAYLIB) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

triangle: triangle.c
	$(CC) -o triangle triangle.c $(CFLAGS) -I $(RAYLIB) -L $(RAYLIB) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
