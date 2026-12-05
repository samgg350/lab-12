#include <stdio.h>
#include <string.h>
#include "grid.h"

/* Tip: remove the line end with   line[strcspn(line, "\r\n")] = '\0';   */
int load_grid(const char *fname, Grid *g) {
    /* TODO: read "R C", check 1..MAX_N, then R rows: exact length C, only '0'/'1' */
    (void)fname;
    (void)g;
    return 0;
}

int dfs_fill(Grid *g, int r, int c) {
    /* TODO (recursive):
         outside the map or not '1'  -> return 0
         mark this cell visited ('0') FIRST
         return 1 + the four recursive calls (up, right, down, left) */
    (void)g;
    (void)r;
    (void)c;
    return 0;
}

int count_islands(Grid *g, int *largest) {
    /* TODO: scan every cell; on '1' call dfs_fill, count it, print the ISLAND line, update *largest */
    (void)g;
    *largest = 0;
    return 0;
}
