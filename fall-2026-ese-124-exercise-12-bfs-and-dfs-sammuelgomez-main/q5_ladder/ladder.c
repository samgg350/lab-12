#include <stdio.h>
#include <string.h>
#include "ladder.h"

int load_words(const char *fname, Dict *d) {
    /* TODO: one word per line, skip empty lines.
       Return 1 ok, 0 cannot open, -1 more than MAX_WORDS words or a word too long. */
    d->n = 0;
    FILE *fp = fopen(fname, "r");
    if (fp == NULL)
        return 0;
    char line[100];
    while (fgets(line, sizeof line, fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')
            continue;
        /* already MAX_WORDS words, or no room for the word and its '\0' */
        if (d->n == MAX_WORDS || (int)strlen(line) >= WORD_LEN) {
            fclose(fp);
            return -1;
        }
        strcpy(d->word[d->n], line);    /* the word gets index n */
        d->n++;
    }
    fclose(fp);
    return 1;
}

int find_word(const Dict *d, const char *w) {
    /* TODO */
    for (int i = 0; i < d->n; i++)
        if (strcmp(d->word[i], w) == 0)
            return i;
    return -1;
}

int one_letter_apart(const char *a, const char *b) {
    /* TODO: 1 only if same length AND exactly one position is different */
    if (strlen(a) != strlen(b))
        return 0;                       /* different lengths are never neighbors */
    int diff = 0;
    for (int i = 0; i < (int)strlen(a); i++)
        if (a[i] != b[i])
            diff++;                     /* count the different positions */
    return diff == 1;
}

int ladder_bfs(const Dict *d, int src, int dst, int path[]) {
    /* TODO: BFS over word indexes; neighbors = words one letter apart, tried in FILE order.
       Fill path[0..steps]; return steps, or -1. */
    int queue[MAX_WORDS], parent[MAX_WORDS];
    int seen[MAX_WORDS] = {0};
    int head = 0, tail = 0;
    for (int i = 0; i < d->n; i++)
        parent[i] = -1;                 /* -1 = no parent yet */

    int found = 0;
    seen[src] = 1;                      /* mark seen when we PUSH */
    queue[tail++] = src;
    while (head < tail) {               /* while the queue is not empty */
        int u = queue[head++];
        if (u == dst) {                 /* check the goal right after the pop */
            found = 1;
            break;
        }
        for (int v = 0; v < d->n; v++) {            /* try words in FILE order */
            if (seen[v] == 0 && one_letter_apart(d->word[u], d->word[v]) == 1) {
                seen[v] = 1;
                parent[v] = u;
                queue[tail++] = v;
            }
        }
    }
    if (found == 0)
        return -1;                      /* no ladder */

    /* walk parent[] back from the goal: dst, ..., src */
    int back[MAX_WORDS];
    int len = 0, v = dst;
    while (v != -1) {
        back[len++] = v;
        v = parent[v];
    }

    /* turn it around so path goes src -> dst */
    for (int i = 0; i < len; i++)
        path[i] = back[len - 1 - i];
    return len - 1;                     /* steps = words on the path - 1 */
}

void print_ladder(const Dict *d, const int path[], int steps) {
    /* TODO: cold->cord->card   (no newline) */
    for (int i = 0; i <= steps; i++) {  /* steps + 1 words */
        if (i > 0)
            printf("->");               /* an arrow between words */
        printf("%s", d->word[path[i]]);
    }
}
