CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
SRC = main.c bst.c heap.c historico.c relatorios.c

.PHONY: all clean
all:
	$(CC) $(CFLAGS) $(SRC) -o cityroute

clean:
	rm -f cityroute
