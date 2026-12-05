# ESE 124 Exercise 12 - q4_brobank
# TODO: finish this Makefile. Use q1_islands/Makefile as your pattern.
#   make        must build the program  network  from main.c and network.c
#               (list network.h as a dependency too, so editing it rebuilds)
#   make run    builds and runs ./network
#   make clean  removes the program - NOT the .txt data files
# Reminder: the command line under a target must start with a TAB, not spaces.

CC     = gcc
CFLAGS = -Wall -Wextra -std=c11

# TODO: network target
network: main.c network.c network.h
	$(CC) $(CFLAGS) main.c network.c -o network

# TODO: run target
run: network
	./network

# TODO: clean target
clean:
	rm -f network network.exe

.PHONY: run clean
