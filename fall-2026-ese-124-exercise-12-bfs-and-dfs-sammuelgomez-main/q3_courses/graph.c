#include <stdio.h>
#include <string.h>
#include "graph.h"

int find_course(const Graph *g, const char *name) {
    /* TODO: strcmp against every name */
    for (int i = 0; i < g->n; i++) {
        if (strcmp(g->name[i], name) == 0) {
            return i;
        }
    }

    /* not found */
    return -1;
}

int load_courses(const char *fname, Graph *g, int *edges) {
    /* TODO: memset(g, 0, sizeof *g); read n, n names, then the PRE lines.
       Tip: sscanf(line, "PRE %15s %15s %1s", a, b, extra) == 2  means exactly 2 names. */
    FILE *fp;
    char line[100];
    char a[NAME_LEN];
    char b[NAME_LEN];
    char extra[2];
    int from, to;

    /* start with no courses and no edges */
    memset(g, 0, sizeof *g);
    *edges = 0;

    /* open the file */
    fp = fopen(fname, "r");
    if (fp == NULL) {
        return 0;
    }

    /* first line: the number of courses */
    if (fgets(line, 100, fp) == NULL) {
        fclose(fp);
        return -1;
    }
    if (sscanf(line, "%d", &g->n) != 1) {
        fclose(fp);
        return -1;
    }

    /* n must be 1 to MAX_C */
    if (g->n < 1 || g->n > MAX_C) {
        fclose(fp);
        return -1;
    }

    /* read the n course names */
    for (int i = 0; i < g->n; i++) {
        /* a name is missing */
        if (fgets(line, 100, fp) == NULL) {
            fclose(fp);
            return -1;
        }
        if (sscanf(line, "%15s", g->name[i]) != 1) {
            fclose(fp);
            return -1;
        }
    }

    /* read the PRE lines until the end of the file */
    while (fgets(line, 100, fp) != NULL) {
        /* remove the line end */
        line[strcspn(line, "\r\n")] = '\0';

        /* skip empty lines */
        if (strlen(line) > 0) {
            from = -1;
            to = -1;

            /* PRE and exactly 2 names */
            if (sscanf(line, "PRE %15s %15s %1s", a, b, extra) == 2) {
                from = find_course(g, a);
                to = find_course(g, b);
            }

            /* bad line or a course we do not know */
            if (from == -1 || to == -1) {
                printf("UNKNOWN %s\n", line);
            } else {
                /* take a before b */
                g->adj[from][to] = 1;
                *edges = *edges + 1;
            }
        }
    }

    fclose(fp);
    return 1;
}

int dfs_visit(const Graph *g, int u, int color[], int post[], int *count) {
    /* TODO (recursive): u becomes GRAY; for every v with adj[u][v]:
         GRAY -> cycle (return 1);  WHITE -> visit it (pass a cycle up)
       u becomes BLACK; post[(*count)++] = u; return 0 */

    /* u is on the path we are walking now */
    color[u] = GRAY;

    for (int v = 0; v < g->n; v++) {
        if (g->adj[u][v] == 1) {
            /* v is still on the path so we went in a circle */
            if (color[v] == GRAY) {
                return 1;
            }

            /* v is new so visit it */
            if (color[v] == WHITE) {
                /* if v found a cycle pass it up */
                if (dfs_visit(g, v, color, post, count) == 1) {
                    return 1;
                }
            }
        }
    }

    /* u is done */
    color[u] = BLACK;

    /* put u at the end of post and add 1 to count */
    post[(*count)++] = u;
    return 0;
}

int topo_order(const Graph *g, int order[]) {
    /* TODO: dfs_visit from EVERY white course; order = post[] read BACKWARDS */
    int color[MAX_C];
    int post[MAX_C];
    int count = 0;

    /* every course starts WHITE */
    for (int i = 0; i < g->n; i++) {
        color[i] = WHITE;
    }

    /* start a DFS from every course that is still WHITE */
    for (int i = 0; i < g->n; i++) {
        if (color[i] == WHITE) {
            if (dfs_visit(g, i, color, post, &count) == 1) {
                return 0;
            }
        }
    }

    /* the study order is post read backwards */
    for (int i = 0; i < g->n; i++) {
        order[i] = post[g->n - 1 - i];
    }

    return 1;
}

int semesters(const Graph *g) {
    /* TODO: level[] = 1 for all; walk the topo order and push level[u] + 1 to each next course */
    int order[MAX_C];
    int level[MAX_C];
    int u;
    int most = 0;

    /* get the study order */
    topo_order(g, order);

    /* every course can be taken in semester 1 at first */
    for (int i = 0; i < g->n; i++) {
        level[i] = 1;
    }

    /* walk the study order */
    for (int i = 0; i < g->n; i++) {
        u = order[i];

        /* every course after u must be at least one semester later */
        for (int v = 0; v < g->n; v++) {
            if (g->adj[u][v] == 1) {
                if (level[u] + 1 > level[v]) {
                    level[v] = level[u] + 1;
                }
            }
        }
    }

    /* the answer is the biggest level */
    for (int i = 0; i < g->n; i++) {
        if (level[i] > most) {
            most = level[i];
        }
    }

    return most;
}
