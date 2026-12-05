#include <stdio.h>
#include <string.h>
#include "crate.h"

void q_init(Queue *q) {
    /* TODO: empty queue: head = tail = 0 */
    q->head = q->tail = 0;
}

int q_is_empty(const Queue *q) {
    /* TODO */
    return q->head == q->tail;          /* empty when head caught up to tail */
}

void q_push(Queue *q, int r, int c, int minute) {
    /* TODO: write at index tail, then tail++ */
    q->r[q->tail] = r;
    q->c[q->tail] = c;
    q->minute[q->tail] = minute;
    q->tail++;
}

void q_pop(Queue *q, int *r, int *c, int *minute) {
    /* TODO: read at index head, then head++ */
    *r = q->r[q->head];
    *c = q->c[q->head];
    *minute = q->minute[q->head];
    q->head++;
}

int load_crate(const char *fname, Crate *k) {
    /* TODO: like load_grid in Q1, but the cells are '0', '1' or '2' */
    FILE *fp = fopen(fname, "r");
    if (fp == NULL)
        return 0;
    char line[100];

    /* first line: R and C */
    if (fgets(line, sizeof line, fp) == NULL || sscanf(line, "%d %d", &k->rows, &k->cols) != 2) {
        fclose(fp);
        return -1;
    }
    /* R and C must be 1 to MAX_N */
    if (k->rows < 1 || k->rows > MAX_N || k->cols < 1 || k->cols > MAX_N) {
        fclose(fp);
        return -1;
    }

    /* the R rows */
    for (int r = 0; r < k->rows; r++) {
        if (fgets(line, sizeof line, fp) == NULL) {     /* a row is missing */
            fclose(fp);
            return -1;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if ((int)strlen(line) != k->cols) {             /* not exactly C chars */
            fclose(fp);
            return -1;
        }
        for (int c = 0; c < k->cols; c++) {
            if (line[c] != '0' && line[c] != '1' && line[c] != '2') {   /* only '0', '1' or '2' */
                fclose(fp);
                return -1;
            }
        }
        strcpy(k->cell[r], line);                       /* save the row */
    }
    fclose(fp);
    return 1;
}

int count_cells(const Crate *k, char ch) {
    /* TODO */
    int count = 0;
    for (int r = 0; r < k->rows; r++)
        for (int c = 0; c < k->cols; c++)
            if (k->cell[r][c] == ch)
                count++;
    return count;
}

int rot_all(Crate *k) {
    /* TODO: 1. push EVERY '2' with minute 0
             2. while the queue is not empty: pop; for each fresh neighbor:
                make it '2' NOW, push it with minute + 1, count it for that minute
             3. print MINUTE m ROTTED=k for m = 1 .. last; return last
       Tip: declare the Queue as  static Queue q;  (it is big). */
    static Queue q;
    int rotted[Q_CAP + 1] = {0};        /* rotted[m] = how many rot in minute m */
    int last = 0;

    /* 1. push EVERY rotten orange with minute 0 */
    q_init(&q);
    for (int r = 0; r < k->rows; r++)
        for (int c = 0; c < k->cols; c++)
            if (k->cell[r][c] == '2')
                q_push(&q, r, c, 0);

    /* 2. BFS: take out one rotten orange, rot its fresh neighbors */
    while (q_is_empty(&q) == 0) {
        int r, c, minute;
        q_pop(&q, &r, &c, &minute);
        last = minute;                  /* minutes come out in order, so the last one is the biggest */

        if (r - 1 >= 0 && k->cell[r - 1][c] == '1') {         /* up */
            k->cell[r - 1][c] = '2';                            /* rot it NOW */
            q_push(&q, r - 1, c, minute + 1);
            rotted[minute + 1]++;
        }
        if (c + 1 < k->cols && k->cell[r][c + 1] == '1') {    /* right */
            k->cell[r][c + 1] = '2';
            q_push(&q, r, c + 1, minute + 1);
            rotted[minute + 1]++;
        }
        if (r + 1 < k->rows && k->cell[r + 1][c] == '1') {    /* down */
            k->cell[r + 1][c] = '2';
            q_push(&q, r + 1, c, minute + 1);
            rotted[minute + 1]++;
        }
        if (c - 1 >= 0 && k->cell[r][c - 1] == '1') {         /* left */
            k->cell[r][c - 1] = '2';
            q_push(&q, r, c - 1, minute + 1);
            rotted[minute + 1]++;
        }
    }

    /* 3. one line for every minute */
    for (int m = 1; m <= last; m++)
        printf("MINUTE %d ROTTED=%d\n", m, rotted[m]);
    return last;
}
