# ESE 124 Exercise 12 - q5_ladder
# TODO: finish this Makefile. Use q1_islands/Makefile as your pattern.
#   make        must build the program  ladder  from main.c and ladder.c
#               (list ladder.h as a dependency too, so editing it rebuilds)
#   make run    builds and runs ./ladder
#   make clean  removes the program - NOT the .txt data files
# Reminder: the command line under a target must start with a TAB, not spaces.

CC     = gcc
CFLAGS = -Wall -Wextra -std=c11

# TODO: ladder target
ladder: main.c ladder.c ladder.h
	$(CC) $(CFLAGS) main.c ladder.c -o ladder

# TODO: run target
run: ladder
	./ladder

# TODO: clean target
clean:
	rm -f ladder ladder.exe

.PHONY: run clean
