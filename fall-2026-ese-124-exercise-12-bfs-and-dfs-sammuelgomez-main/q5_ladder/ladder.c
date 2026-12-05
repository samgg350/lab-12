#include <stdio.h>
#include <string.h>
#include "ladder.h"

int load_words(const char *fname, Dict *d) {
    /* TODO: one word per line, skip empty lines.
       Return 1 ok, 0 cannot open, -1 more than MAX_WORDS words or a word too long. */
    (void)fname;
    d->n = 0;
    return 0;
}

int find_word(const Dict *d, const char *w) {
    /* TODO */
    (void)d;
    (void)w;
    return -1;
}

int one_letter_apart(const char *a, const char *b) {
    /* TODO: 1 only if same length AND exactly one position is different */
    (void)a;
    (void)b;
    return 0;
}

int ladder_bfs(const Dict *d, int src, int dst, int path[]) {
    /* TODO: BFS over word indexes; neighbors = words one letter apart, tried in FILE order.
       Fill path[0..steps]; return steps, or -1. */
    (void)d;
    (void)src;
    (void)dst;
    (void)path;
    return -1;
}

void print_ladder(const Dict *d, const int path[], int steps) {
    /* TODO: cold->cord->card   (no newline) */
    (void)d;
    (void)path;
    (void)steps;
}
