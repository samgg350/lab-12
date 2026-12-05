#include <stdio.h>
#include <string.h>
#include "graph.h"

int find_course(const Graph *g, const char *name) {
    /* TODO: strcmp against every name */
    for (int i = 0; i < g->n; i++)
        if (strcmp(g->name[i], name) == 0)
            return i;
    return -1;
}

int load_courses(const char *fname, Graph *g, int *edges) {
    /* TODO: memset(g, 0, sizeof *g); read n, n names, then the PRE lines.
       Tip: sscanf(line, "PRE %15s %15s %1s", a, b, extra) == 2  means exactly 2 names. */
    memset(g, 0, sizeof *g);
    *edges = 0;
    FILE *fp = fopen(fname, "r");
    if (fp == NULL)
        return 0;
    char line[100];

    /* first line: n, it must be 1 to MAX_C */
    if (fgets(line, sizeof line, fp) == NULL || sscanf(line, "%d", &g->n) != 1) {
        fclose(fp);
        return -1;
    }
    if (g->n < 1 || g->n > MAX_C) {
        fclose(fp);
        return -1;
    }

    /* the n course names, one per line */
    for (int i = 0; i < g->n; i++) {
        if (fgets(line, sizeof line, fp) == NULL || sscanf(line, "%15s", g->name[i]) != 1) {
            fclose(fp);
            return -1;
        }
    }

    /* the PRE lines */
    char a[NAME_LEN], b[NAME_LEN], extra[2];
    while (fgets(line, sizeof line, fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')
            continue;
        int from = -1, to = -1;
        if (sscanf(line, "PRE %15s %15s %1s", a, b, extra) == 2) {    /* exactly 2 names */
            from = find_course(g, a);
            to = find_course(g, b);
        }
        if (from == -1 || to == -1) {
            printf("UNKNOWN %s\n", line);                   /* bad line or unknown course */
        } else {
            g->adj[from][to] = 1;                           /* take a before b */
            (*edges)++;
        }
    }
    fclose(fp);
    return 1;
}

int dfs_visit(const Graph *g, int u, int color[], int post[], int *count) {
    /* TODO (recursive): u becomes GRAY; for every v with adj[u][v]:
         GRAY -> cycle (return 1);  WHITE -> visit it (pass a cycle up)
       u becomes BLACK; post[(*count)++] = u; return 0 */
    color[u] = GRAY;                    /* u is on the path we walk now */
    for (int v = 0; v < g->n; v++) {
        if (g->adj[u][v] == 1) {
            if (color[v] == GRAY)
                return 1;               /* back to the path: a cycle */
            if (color[v] == WHITE)
                if (dfs_visit(g, v, color, post, count) == 1)
                    return 1;           /* pass the cycle up */
        }
    }
    color[u] = BLACK;                   /* u is done */
    post[(*count)++] = u;               /* add u to the end of post */
    return 0;
}

int topo_order(const Graph *g, int order[]) {
    /* TODO: dfs_visit from EVERY white course; order = post[] read BACKWARDS */
    int color[MAX_C], post[MAX_C];
    int count = 0;
    for (int i = 0; i < g->n; i++)
        color[i] = WHITE;               /* every course starts WHITE */

    for (int i = 0; i < g->n; i++)
        if (color[i] == WHITE)
            if (dfs_visit(g, i, color, post, &count) == 1)
                return 0;               /* cycle */

    /* the study order is post read BACKWARDS */
    for (int i = 0; i < g->n; i++)
        order[i] = post[g->n - 1 - i];
    return 1;
}

int semesters(const Graph *g) {
    /* TODO: level[] = 1 for all; walk the topo order and push level[u] + 1 to each next course */
    int order[MAX_C], level[MAX_C];
    topo_order(g, order);
    for (int i = 0; i < g->n; i++)
        level[i] = 1;                   /* every course starts in semester 1 */

    /* walk the study order: a next course is at least one semester later */
    for (int i = 0; i < g->n; i++) {
        int u = order[i];
        for (int v = 0; v < g->n; v++)
            if (g->adj[u][v] == 1 && level[u] + 1 > level[v])
                level[v] = level[u] + 1;
    }

    /* the answer is the biggest level */
    int most = 0;
    for (int i = 0; i < g->n; i++)
        if (level[i] > most)
            most = level[i];
    return most;
}
