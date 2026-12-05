#include <stdio.h>
#include <string.h>
#include "crate.h"

void q_init(Queue *q) {
    /* TODO: empty queue: head = tail = 0 */
    q->head = 0;
    q->tail = 0;
}

int q_is_empty(const Queue *q) {
    /* TODO */
    /* the queue is empty when head has caught up to tail */
    if (q->head == q->tail) {
        return 1;
    }
    return 0;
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
    FILE *fp;
    char line[100];
    int len;

    /* open the file */
    fp = fopen(fname, "r");
    if (fp == NULL) {
        return 0;
    }

    /* read the first line */
    if (fgets(line, 100, fp) == NULL) {
        fclose(fp);
        return -1;
    }

    /* the first line must have R and C */
    if (sscanf(line, "%d %d", &k->rows, &k->cols) != 2) {
        fclose(fp);
        return -1;
    }

    /* R and C must be 1 to MAX_N */
    if (k->rows < 1 || k->rows > MAX_N || k->cols < 1 || k->cols > MAX_N) {
        fclose(fp);
        return -1;
    }

    /* read the R rows */
    for (int r = 0; r < k->rows; r++) {
        /* a row is missing */
        if (fgets(line, 100, fp) == NULL) {
            fclose(fp);
            return -1;
        }

        /* remove the line end */
        line[strcspn(line, "\r\n")] = '\0';

        /* the row must have exactly C chars */
        len = strlen(line);
        if (len != k->cols) {
            fclose(fp);
            return -1;
        }

        /* every char must be '0', '1' or '2' */
        for (int c = 0; c < k->cols; c++) {
            if (line[c] != '0' && line[c] != '1' && line[c] != '2') {
                fclose(fp);
                return -1;
            }
        }

        /* save the row in the crate */
        strcpy(k->cell[r], line);
    }

    fclose(fp);
    return 1;
}

int count_cells(const Crate *k, char ch) {
    /* TODO */
    int count = 0;

    /* look at every cell and count the ones that match ch */
    for (int r = 0; r < k->rows; r++) {
        for (int c = 0; c < k->cols; c++) {
            if (k->cell[r][c] == ch) {
                count++;
            }
        }
    }

    return count;
}

int rot_all(Crate *k) {
    /* TODO: 1. push EVERY '2' with minute 0
             2. while the queue is not empty: pop; for each fresh neighbor:
                make it '2' NOW, push it with minute + 1, count it for that minute
             3. print MINUTE m ROTTED=k for m = 1 .. last; return last
       Tip: declare the Queue as  static Queue q;  (it is big). */
    static Queue q;
    int rotted[Q_CAP + 1];   /* rotted[m] = how many oranges rot in minute m */
    int last = 0;
    int r, c, minute;

    /* no orange has rotted in any minute yet */
    for (int m = 0; m <= Q_CAP; m++) {
        rotted[m] = 0;
    }

    /* 1. push EVERY rotten orange with minute 0 */
    q_init(&q);
    for (r = 0; r < k->rows; r++) {
        for (c = 0; c < k->cols; c++) {
            if (k->cell[r][c] == '2') {
                q_push(&q, r, c, 0);
            }
        }
    }

    /* 2. BFS: take out one rotten orange at a time */
    while (q_is_empty(&q) == 0) {
        q_pop(&q, &r, &c, &minute);

        /* BFS takes them out in minute order, so the last one has the biggest minute */
        last = minute;

        /* up: fresh orange rots NOW in the next minute */
        if (r - 1 >= 0 && k->cell[r - 1][c] == '1') {
            k->cell[r - 1][c] = '2';
            q_push(&q, r - 1, c, minute + 1);
            rotted[minute + 1]++;
        }

        /* right */
        if (c + 1 < k->cols && k->cell[r][c + 1] == '1') {
            k->cell[r][c + 1] = '2';
            q_push(&q, r, c + 1, minute + 1);
            rotted[minute + 1]++;
        }

        /* down */
        if (r + 1 < k->rows && k->cell[r + 1][c] == '1') {
            k->cell[r + 1][c] = '2';
            q_push(&q, r + 1, c, minute + 1);
            rotted[minute + 1]++;
        }

        /* left */
        if (c - 1 >= 0 && k->cell[r][c - 1] == '1') {
            k->cell[r][c - 1] = '2';
            q_push(&q, r, c - 1, minute + 1);
            rotted[minute + 1]++;
        }
    }

    /* 3. print how many rotted in each minute */
    for (int m = 1; m <= last; m++) {
        printf("MINUTE %d ROTTED=%d\n", m, rotted[m]);
    }

    return last;
}
