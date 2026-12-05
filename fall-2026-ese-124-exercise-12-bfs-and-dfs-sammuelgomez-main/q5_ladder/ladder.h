#ifndef LADDER_H
#define LADDER_H

#define MAX_WORDS 300
#define WORD_LEN 12

/* The dictionary: an ARRAY of words in file order (no linked list). */
typedef struct {
    int n;
    char word[MAX_WORDS][WORD_LEN];
} Dict;

/* TODO: add the prototype of EVERY function in ladder.c here:
     load_words, find_word, one_letter_apart, ladder_bfs, print_ladder */
int load_words(const char *fname, Dict *d);
int find_word(const Dict *d, const char *w);
int one_letter_apart(const char *a, const char *b);
int ladder_bfs(const Dict *d, int src, int dst, int path[]);
void print_ladder(const Dict *d, const int path[], int steps);

#endif
