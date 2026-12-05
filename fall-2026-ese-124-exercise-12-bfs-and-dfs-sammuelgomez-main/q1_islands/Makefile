# ESE 124 Exercise 12 - q1_islands
#   make        build ./islands
#   make run    build and run it
#   make clean  remove the program (keeps the .txt data files)
CC     = gcc
CFLAGS = -Wall -Wextra -std=c11

islands: main.c grid.c grid.h
	$(CC) $(CFLAGS) main.c grid.c -o islands

run: islands
	./islands

clean:
	rm -f islands islands.exe

.PHONY: run clean
