#include <stdio.h>
#include <string.h>
#include "grid.h"

/* Tip: remove the line end with   line[strcspn(line, "\r\n")] = '\0';   */
int load_grid(const char *fname, Grid *g) {
    /* TODO: read "R C", check 1..MAX_N, then R rows: exact length C, only '0'/'1' */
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
    if (sscanf(line, "%d %d", &g->rows, &g->cols) != 2) {
        fclose(fp);
        return -1;
    }

    /* R and C must be 1 to MAX_N */
    if (g->rows < 1 || g->rows > MAX_N || g->cols < 1 || g->cols > MAX_N) {
        fclose(fp);
        return -1;
    }

    /* read the R rows */
    for (int r = 0; r < g->rows; r++) {
        /* a row is missing */
        if (fgets(line, 100, fp) == NULL) {
            fclose(fp);
            return -1;
        }

        /* remove the line end */
        line[strcspn(line, "\r\n")] = '\0';

        /* the row must have exactly C chars */
        len = strlen(line);
        if (len != g->cols) {
            fclose(fp);
            return -1;
        }

        /* every char must be '0' or '1' */
        for (int c = 0; c < g->cols; c++) {
            if (line[c] != '0' && line[c] != '1') {
                fclose(fp);
                return -1;
            }
        }

        /* save the row in the grid */
        strcpy(g->cell[r], line);
    }

    fclose(fp);
    return 1;
}

int dfs_fill(Grid *g, int r, int c) {
    /* TODO (recursive):
         outside the map or not '1'  -> return 0
         mark this cell visited ('0') FIRST
         return 1 + the four recursive calls (up, right, down, left) */

    /* outside the map */
    if (r < 0 || r >= g->rows || c < 0 || c >= g->cols) {
        return 0;
    }

    /* water or already visited */
    if (g->cell[r][c] != '1') {
        return 0;
    }

    /* mark this cell visited FIRST so we never count it again */
    g->cell[r][c] = '0';

    /* this cell is 1, then add the land from up, right, down, left */
    return 1 + dfs_fill(g, r - 1, c)
             + dfs_fill(g, r, c + 1)
             + dfs_fill(g, r + 1, c)
             + dfs_fill(g, r, c - 1);
}

int count_islands(Grid *g, int *largest) {
    /* TODO: scan every cell; on '1' call dfs_fill, count it, print the ISLAND line, update *largest */
    int count = 0;
    int size;

    *largest = 0;

    /* scan row by row, left to right */
    for (int r = 0; r < g->rows; r++) {
        for (int c = 0; c < g->cols; c++) {
            /* land we have not visited yet means a new island */
            if (g->cell[r][c] == '1') {
                size = dfs_fill(g, r, c);
                count++;
                printf("ISLAND %d AT (%d,%d) SIZE=%d\n", count, r, c, size);

                /* keep the biggest size */
                if (size > *largest) {
                    *largest = size;
                }
            }
        }
    }

    return count;
}
