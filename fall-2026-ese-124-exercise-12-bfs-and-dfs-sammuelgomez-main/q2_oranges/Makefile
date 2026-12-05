# ESE 124 Exercise 12 - q2_oranges
#   make        build ./oranges
#   make run    build and run it
#   make clean  remove the program (keeps the .txt data files)
CC     = gcc
CFLAGS = -Wall -Wextra -std=c11

oranges: main.c crate.c crate.h
	$(CC) $(CFLAGS) main.c crate.c -o oranges

run: oranges
	./oranges

clean:
	rm -f oranges oranges.exe

.PHONY: run clean
