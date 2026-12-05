# ESE 124 Exercise 12 - q3_courses
# TODO: finish this Makefile. Use q1_islands/Makefile as your pattern.
#   make        must build the program  schedule  from main.c and graph.c
#               (list graph.h as a dependency too, so editing it rebuilds)
#   make run    builds and runs ./schedule
#   make clean  removes the program - NOT the .txt data files
# Reminder: the command line under a target must start with a TAB, not spaces.

CC     = gcc
CFLAGS = -Wall -Wextra -std=c11

# TODO: schedule target
schedule: main.c graph.c graph.h
	$(CC) $(CFLAGS) main.c graph.c -o schedule

# TODO: run target
run: schedule
	./schedule

# TODO: clean target
clean:
	rm -f schedule schedule.exe

.PHONY: run clean
