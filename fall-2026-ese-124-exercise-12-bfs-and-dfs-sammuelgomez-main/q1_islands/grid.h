#ifndef GRID_H
#define GRID_H

#define MAX_N 20

/* A map of land ('1') and water ('0'). rows, cols are 1..MAX_N. */
typedef struct {
    int rows, cols;
    char cell[MAX_N][MAX_N + 1];
} Grid;

/* Read the file. Returns 1 = ok, 0 = cannot open, -1 = invalid grid. */
int load_grid(const char *fname, Grid *g);

/* Recursive DFS: sink the island that contains (r, c) (turn '1' into '0')
   and return how many land cells it had. Returns 0 for water / outside. */
int dfs_fill(Grid *g, int r, int c);

/* Scan row by row; for every island print  ISLAND k AT (r,c) SIZE=s.
   Returns the number of islands, *largest = size of the biggest one. */
int count_islands(Grid *g, int *largest);

#endif
