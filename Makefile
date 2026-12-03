CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
SRC = src/main.c src/bst.c src/heap.c src/historico.c src/relatorios.c
TARGET = cityroute

.PHONY: all run clean

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) -lm

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe