#include <stdio.h>
#include <string.h>
#include "grid.h"

/* Tip: remove the line end with   line[strcspn(line, "\r\n")] = '\0';   */
int load_grid(const char *fname, Grid *g) {
    /* TODO: read "R C", check 1..MAX_N, then R rows: exact length C, only '0'/'1' */
    FILE *fp = fopen(fname, "r");
    if (fp == NULL)
        return 0;
    char line[100];

    /* first line: R and C */
    if (fgets(line, sizeof line, fp) == NULL || sscanf(line, "%d %d", &g->rows, &g->cols) != 2) {
        fclose(fp);
        return -1;
    }
    /* R and C must be 1 to MAX_N */
    if (g->rows < 1 || g->rows > MAX_N || g->cols < 1 || g->cols > MAX_N) {
        fclose(fp);
        return -1;
    }

    /* the R rows */
    for (int r = 0; r < g->rows; r++) {
        if (fgets(line, sizeof line, fp) == NULL) {     /* a row is missing */
            fclose(fp);
            return -1;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if ((int)strlen(line) != g->cols) {             /* not exactly C chars */
            fclose(fp);
            return -1;
        }
        for (int c = 0; c < g->cols; c++) {
            if (line[c] != '0' && line[c] != '1') {     /* only '0' or '1' */
                fclose(fp);
                return -1;
            }
        }
        strcpy(g->cell[r], line);                       /* save the row */
    }
    fclose(fp);
    return 1;
}

int dfs_fill(Grid *g, int r, int c) {
    /* TODO (recursive):
         outside the map or not '1'  -> return 0
         mark this cell visited ('0') FIRST
         return 1 + the four recursive calls (up, right, down, left) */
    if (r < 0 || r >= g->rows || c < 0 || c >= g->cols)
        return 0;                       /* outside the map */
    if (g->cell[r][c] != '1')
        return 0;                       /* water or already visited */

    g->cell[r][c] = '0';                /* mark it visited FIRST */

    /* this cell + the land up, right, down, left */
    return 1 + dfs_fill(g, r - 1, c)
             + dfs_fill(g, r, c + 1)
             + dfs_fill(g, r + 1, c)
             + dfs_fill(g, r, c - 1);
}

int count_islands(Grid *g, int *largest) {
    /* TODO: scan every cell; on '1' call dfs_fill, count it, print the ISLAND line, update *largest */
    int count = 0;
    *largest = 0;

    /* scan row by row, left to right */
    for (int r = 0; r < g->rows; r++) {
        for (int c = 0; c < g->cols; c++) {
            if (g->cell[r][c] == '1') {                 /* land not visited yet = a new island */
                int size = dfs_fill(g, r, c);
                count++;
                printf("ISLAND %d AT (%d,%d) SIZE=%d\n", count, r, c, size);
                if (size > *largest)
                    *largest = size;                    /* keep the biggest */
            }
        }
    }
    return count;
}
