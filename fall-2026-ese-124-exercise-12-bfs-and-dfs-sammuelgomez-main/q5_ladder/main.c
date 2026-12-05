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
    printf("TODO: Q5\n");
    return 0;
}
