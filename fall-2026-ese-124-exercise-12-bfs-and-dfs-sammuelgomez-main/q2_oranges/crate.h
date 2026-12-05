#ifndef CRATE_H
#define CRATE_H

#define MAX_N 20
#define Q_CAP (MAX_N * MAX_N)

/* '0' = empty, '1' = fresh orange, '2' = rotten orange */
typedef struct {
    int rows, cols;
    char cell[MAX_N][MAX_N + 1];
} Crate;

/* An array queue of cells (no linked list). Each item remembers its minute. */
typedef struct {
    int r[Q_CAP], c[Q_CAP], minute[Q_CAP];
    int head, tail;            /* items are r[head .. tail-1] */
} Queue;

void q_init(Queue *q);
int  q_is_empty(const Queue *q);
void q_push(Queue *q, int r, int c, int minute);
void q_pop(Queue *q, int *r, int *c, int *minute);

/* Read the file. Returns 1 = ok, 0 = cannot open, -1 = invalid crate. */
int load_crate(const char *fname, Crate *k);

/* Count the cells that hold character ch ('1' = fresh, '2' = rotten). */
int count_cells(const Crate *k, char ch);

/* Multi-source BFS. Prints  MINUTE m ROTTED=n  for every minute in which
   at least one orange rots. Returns the last minute (0 if nothing rots). */
int rot_all(Crate *k);

#endif
