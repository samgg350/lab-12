/*
 * ESE 124 - Exercise 12 - Q3: Course Schedule - DFS with 3 colors (20 points)
 * Interview twin: "Course Schedule I / II" + "Parallel Courses".
 *
 * courses.txt: n (1..20), then n course names (one per line), then lines  PRE A B  (A before B).
 * A PRE line with an unknown course or a wrong format prints  UNKNOWN <line>  and is skipped.
 * Print COURSES=<n>, PREREQS=<accepted PRE lines>, then
 *   no cycle: CYCLE=NO, ORDER=<all courses, comma separated, every prerequisite first>, SEMESTERS=<k>
 *   cycle:    CYCLE=YES, ORDER=NONE, SEMESTERS=NONE
 * SEMESTERS = number of courses on the longest prerequisite chain. ANY valid ORDER passes.
 * Missing file: Cannot open courses.txt   Bad header / names: Invalid course list   (both return 1)
 * Rules: dfs_visit MUST be recursive. Adjacency MATRIX only - no linked lists.
 *
 * Expected output (see expected_output.txt):
 *     UNKNOWN PRE CSE214 ESE345
 *     COURSES=8
 *     PREREQS=8
 *     CYCLE=NO
 *     ORDER=PHY131,AMS151,AMS161,ESE271,ESE123,ESE124,ESE224,ESE345
 *     SEMESTERS=4
 */
#include <stdio.h>
#include "graph.h"

int main(void) {
    /* TODO */
    Graph g;
    int edges;
    int result;
    int order[MAX_C];

    /* read the courses (UNKNOWN lines are printed here) */
    result = load_courses("courses.txt", &g, &edges);
    if (result == 0) {
        printf("Cannot open courses.txt\n");
        return 1;
    }
    if (result == -1) {
        printf("Invalid course list\n");
        return 1;
    }

    printf("COURSES=%d\n", g.n);
    printf("PREREQS=%d\n", edges);

    /* topo_order gives 0 when there is a cycle */
    if (topo_order(&g, order) == 0) {
        printf("CYCLE=YES\n");
        printf("ORDER=NONE\n");
        printf("SEMESTERS=NONE\n");
    } else {
        printf("CYCLE=NO\n");

        /* print the names with a comma between them */
        printf("ORDER=");
        for (int i = 0; i < g.n; i++) {
            if (i > 0) {
                printf(",");
            }
            printf("%s", g.name[order[i]]);
        }
        printf("\n");

        printf("SEMESTERS=%d\n", semesters(&g));
    }

    return 0;
}
