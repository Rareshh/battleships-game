CC=gcc
CFLAGS=-Wall -lm -Wextra -std=c99

TARGETS=battleships

build: $(TARGETS)

battleships: battleships.c game.o hill_cipher.o extension.o
	$(CC) $(CFLAGS) battleships.c game.o hill_cipher.o extension.o -lm -o battleships

game.o: game.c game.h
	$(CC) $(CFLAGS) -c game.c -o game.o

hill_cipher.o: hill_cipher.c hill_cipher.h
	$(CC) $(CFLAGS) -c hill_cipher.c -o hill_cipher.o

extension.o: extension.c extension.h
	$(CC) $(CFLAGS) -c extension.c -o extension.o

clean:
	rm -f $(TARGETS)

.PHONY: clean
