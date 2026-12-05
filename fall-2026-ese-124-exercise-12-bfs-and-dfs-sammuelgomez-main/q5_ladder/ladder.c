#include <stdio.h>
#include <string.h>
#include "ladder.h"

int load_words(const char *fname, Dict *d) {
    /* TODO: one word per line, skip empty lines.
       Return 1 ok, 0 cannot open, -1 more than MAX_WORDS words or a word too long. */
    FILE *fp;
    char line[100];
    int len;

    d->n = 0;

    /* open the file */
    fp = fopen(fname, "r");
    if (fp == NULL) {
        return 0;
    }

    /* read one word per line */
    while (fgets(line, 100, fp) != NULL) {
        /* remove the line end */
        line[strcspn(line, "\r\n")] = '\0';
        len = strlen(line);

        /* skip empty lines */
        if (len > 0) {
            /* already full with MAX_WORDS words */
            if (d->n == MAX_WORDS) {
                fclose(fp);
                return -1;
            }

            /* the word and its '\0' must fit in WORD_LEN */
            if (len >= WORD_LEN) {
                fclose(fp);
                return -1;
            }

            /* save the word at index n */
            strcpy(d->word[d->n], line);
            d->n++;
        }
    }

    fclose(fp);
    return 1;
}

int find_word(const Dict *d, const char *w) {
    /* TODO */
    for (int i = 0; i < d->n; i++) {
        if (strcmp(d->word[i], w) == 0) {
            return i;
        }
    }

    /* not found */
    return -1;
}

int one_letter_apart(const char *a, const char *b) {
    /* TODO: 1 only if same length AND exactly one position is different */
    int len_a = strlen(a);
    int len_b = strlen(b);
    int diff = 0;

    /* different lengths are never neighbors */
    if (len_a != len_b) {
        return 0;
    }

    /* count the positions that are different */
    for (int i = 0; i < len_a; i++) {
        if (a[i] != b[i]) {
            diff++;
        }
    }

    if (diff == 1) {
        return 1;
    }
    return 0;
}

int ladder_bfs(const Dict *d, int src, int dst, int path[]) {
    /* TODO: BFS over word indexes; neighbors = words one letter apart, tried in FILE order.
       Fill path[0..steps]; return steps, or -1. */
    int queue[MAX_WORDS];
    int seen[MAX_WORDS];
    int parent[MAX_WORDS];
    int back[MAX_WORDS];
    int head = 0;
    int tail = 0;
    int u, v;
    int len;

    /* nobody is seen yet and nobody has a parent */
    for (int i = 0; i < d->n; i++) {
        seen[i] = 0;
        parent[i] = -1;
    }

    /* push the start word and mark it seen */
    seen[src] = 1;
    queue[tail++] = src;

    /* BFS */
    while (head < tail) {
        u = queue[head++];

        /* try every word in file order */
        for (v = 0; v < d->n; v++) {
            /* a neighbor is a word one letter apart */
            if (seen[v] == 0 && one_letter_apart(d->word[u], d->word[v]) == 1) {
                /* mark seen when we push */
                seen[v] = 1;
                parent[v] = u;
                queue[tail++] = v;
            }
        }
    }

    /* we never reached the goal */
    if (seen[dst] == 0) {
        return -1;
    }

    /* walk parent back from the goal to the start */
    len = 0;
    v = dst;
    while (v != -1) {
        back[len] = v;
        len++;
        v = parent[v];
    }

    /* back is goal to start, so turn it around */
    for (int i = 0; i < len; i++) {
        path[i] = back[len - 1 - i];
    }

    /* steps is one less than the number of words on the path */
    return len - 1;
}

void print_ladder(const Dict *d, const int path[], int steps) {
    /* TODO: cold->cord->card   (no newline) */
    /* there are steps + 1 words on the path */
    for (int i = 0; i <= steps; i++) {
        /* put an arrow before every word but the first */
        if (i > 0) {
            printf("->");
        }
        printf("%s", d->word[path[i]]);
    }
}
