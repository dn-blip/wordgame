CC = gcc

CFLAGS = -Wall -Wextra -Wpedantic -std=c89

all: game

game: wordgame.c words.h
	$(CC) $(CFLAGS) -o wg wordgame.c

debug: wordgame.c words.h
	$(CC) $(CFLAGS) -DDEBUG -g -o wg wordgame.c


words.h: words
	./words.py

.PHONY: clean

clean:
	rm -f wg words.h
