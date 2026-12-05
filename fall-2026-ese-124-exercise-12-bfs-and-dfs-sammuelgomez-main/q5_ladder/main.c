/*
 * ESE 124 - Exercise 12 - Q5: Word Ladder - BFS on a graph you never build (25 points)
 * Interview twin: "Word Ladder" (a classic internship interview question).
 *
 * words.txt: the dictionary, one word per line (at most 300 words, at most 11 letters).
 * puzzles.txt: one puzzle per line: "start goal". Change ONE letter per step; every word on the
 * way must be in the dictionary. Two words are neighbors only if they have the same length.
 * Print WORDS=<n>, then for each puzzle:
 *     LADDER cold->cord->card->ward->warm STEPS=4        (shortest; ties: file order wins)
 *     LADDER a b NONE                                    (no ladder)
 *     LADDER a b NOT IN DICTIONARY                       (start or goal missing)
 *     INVALID <line>                                     (not exactly 2 words; not a puzzle)
 * At the end: PUZZLES=<n> and SOLVED=<n>.
 * Missing file: Cannot open words.txt / Cannot open puzzles.txt.  More than 300 words:
 * Invalid dictionary  (return 1).   Arrays only - no linked lists.
 *
 * Expected output (see expected_output.txt):
 *     WORDS=30
 *     LADDER cold->cord->card->ward->warm STEPS=4
 *     LADDER code->node->nose->rose STEPS=3
 *     LADDER cave->gave->give->live->love STEPS=4
 *     LADDER coat->cost STEPS=1
 *     LADDER cold STEPS=0
 *     LADDER bolt->boat->coat->cost->cast->mast STEPS=5
 *     LADDER note->nose->lose->lost->cost->coat->boat->bolt->bold->cold->cord->card->ward STEPS=12
 *     LADDER cold heat NOT IN DICTIONARY
 *     INVALID lost
 *     PUZZLES=8
 *     SOLVED=7
 */
#include <stdio.h>
#include <string.h>
#include "ladder.h"

int main(void) {
    /* TODO. Tip: declare the dictionary as  static Dict d;  (it is big). */
    static Dict d;
    FILE *fp;
    char line[100];
    char a[WORD_LEN];
    char b[WORD_LEN];
    char extra[2];
    int path[MAX_WORDS];
    int result, src, dst, steps;
    int puzzles = 0;
    int solved = 0;

    /* read the dictionary */
    result = load_words("words.txt", &d);
    if (result == 0) {
        printf("Cannot open words.txt\n");
        return 1;
    }
    if (result == -1) {
        printf("Invalid dictionary\n");
        return 1;
    }

    /* open the puzzles */
    fp = fopen("puzzles.txt", "r");
    if (fp == NULL) {
        printf("Cannot open puzzles.txt\n");
        return 1;
    }

    printf("WORDS=%d\n", d.n);

    /* read every puzzle line */
    while (fgets(line, 100, fp) != NULL) {
        /* remove the line end */
        line[strcspn(line, "\r\n")] = '\0';

        /* skip empty lines */
        if (strlen(line) > 0) {

            /* a puzzle must be exactly 2 words */
            if (sscanf(line, "%11s %11s %1s", a, b, extra) != 2) {
                printf("INVALID %s\n", line);
            } else {
                puzzles++;
                src = find_word(&d, a);
                dst = find_word(&d, b);

                if (src == -1 || dst == -1) {
                    printf("LADDER %s %s NOT IN DICTIONARY\n", a, b);
                } else {
                    steps = ladder_bfs(&d, src, dst, path);
                    if (steps == -1) {
                        printf("LADDER %s %s NONE\n", a, b);
                    } else {
                        printf("LADDER ");
                        print_ladder(&d, path, steps);
                        printf(" STEPS=%d\n", steps);
                        solved++;
                    }
                }
            }
        }
    }

    fclose(fp);

    printf("PUZZLES=%d\n", puzzles);
    printf("SOLVED=%d\n", solved);
    return 0;
}
