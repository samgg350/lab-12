#include <stdio.h>
#include <string.h>
#include "crate.h"

void q_init(Queue *q) {
    /* TODO: empty queue: head = tail = 0 */
    (void)q;
}

int q_is_empty(const Queue *q) {
    /* TODO */
    (void)q;
    return 1;
}

void q_push(Queue *q, int r, int c, int minute) {
    /* TODO: write at index tail, then tail++ */
    (void)q;
    (void)r;
    (void)c;
    (void)minute;
}

void q_pop(Queue *q, int *r, int *c, int *minute) {
    /* TODO: read at index head, then head++ */
    (void)q;
    *r = *c = *minute = 0;
}

int load_crate(const char *fname, Crate *k) {
    /* TODO: like load_grid in Q1, but the cells are '0', '1' or '2' */
    (void)fname;
    (void)k;
    return 0;
}

int count_cells(const Crate *k, char ch) {
    /* TODO */
    (void)k;
    (void)ch;
    return 0;
}

int rot_all(Crate *k) {
    /* TODO: 1. push EVERY '2' with minute 0
             2. while the queue is not empty: pop; for each fresh neighbor:
                make it '2' NOW, push it with minute + 1, count it for that minute
             3. print MINUTE m ROTTED=k for m = 1 .. last; return last
       Tip: declare the Queue as  static Queue q;  (it is big). */
    (void)k;
    return 0;
}
