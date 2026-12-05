/*
 * ESE 124 - Exercise 12 - Q1: Number of Islands - recursive DFS (15 points)
 * Interview twin: "Number of Islands" + "Max Area of Island".
 *
 * grid.txt: first line "R C" (1..20), then R rows of '1' (land) and '0' (water).
 * Land cells touch when they are next to each other UP / RIGHT / DOWN / LEFT (corners do NOT count).
 * Scan row by row, left to right. Each time you find land that is not visited yet,
 * call dfs_fill() and print   ISLAND k AT (r,c) SIZE=s
 * At the end print  ISLANDS=<count>  and  LARGEST=<biggest size>  (0 if there is no land).
 * Missing file: Cannot open grid.txt     Bad file: Invalid grid     (both return 1)
 * Rules: dfs_fill MUST be recursive. Arrays only - no linked lists.
 *
 * Expected output (see expected_output.txt):
 *     ISLAND 1 AT (0,0) SIZE=4
 *     ISLAND 2 AT (0,5) SIZE=4
 *     ISLAND 3 AT (1,3) SIZE=3
 *     ISLAND 4 AT (3,5) SIZE=9
 *     ISLAND 5 AT (4,0) SIZE=3
 *     ISLANDS=5
 *     LARGEST=9
 */
#include <stdio.h>
#include "grid.h"

int main(void) {
    /* TODO: load_grid("grid.txt", &g), handle 0 / -1, count_islands, print ISLANDS and LARGEST */
    Grid g;
    int result;
    int count;
    int largest;

    /* read the map */
    result = load_grid("grid.txt", &g);
    if (result == 0) {
        printf("Cannot open grid.txt\n");
        return 1;
    }
    if (result == -1) {
        printf("Invalid grid\n");
        return 1;
    }

    /* find the islands */
    count = count_islands(&g, &largest);
    printf("ISLANDS=%d\n", count);
    printf("LARGEST=%d\n", largest);
    return 0;
}
