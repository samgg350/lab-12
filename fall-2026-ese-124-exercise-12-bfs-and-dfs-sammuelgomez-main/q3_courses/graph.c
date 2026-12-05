#include <stdio.h>
#include <string.h>
#include "graph.h"

int find_course(const Graph *g, const char *name) {
    /* TODO: strcmp against every name */
    (void)g;
    (void)name;
    return -1;
}

int load_courses(const char *fname, Graph *g, int *edges) {
    /* TODO: memset(g, 0, sizeof *g); read n, n names, then the PRE lines.
       Tip: sscanf(line, "PRE %15s %15s %1s", a, b, extra) == 2  means exactly 2 names. */
    (void)fname;
    (void)g;
    *edges = 0;
    return 0;
}

int dfs_visit(const Graph *g, int u, int color[], int post[], int *count) {
    /* TODO (recursive): u becomes GRAY; for every v with adj[u][v]:
         GRAY -> cycle (return 1);  WHITE -> visit it (pass a cycle up)
       u becomes BLACK; post[(*count)++] = u; return 0 */
    (void)g;
    (void)u;
    (void)color;
    (void)post;
    (void)count;
    return 0;
}

int topo_order(const Graph *g, int order[]) {
    /* TODO: dfs_visit from EVERY white course; order = post[] read BACKWARDS */
    (void)g;
    (void)order;
    return 0;
}

int semesters(const Graph *g) {
    /* TODO: level[] = 1 for all; walk the topo order and push level[u] + 1 to each next course */
    (void)g;
    return 0;
}
