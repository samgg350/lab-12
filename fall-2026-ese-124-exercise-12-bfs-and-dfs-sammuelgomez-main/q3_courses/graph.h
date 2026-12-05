#ifndef GRAPH_H
#define GRAPH_H

#define MAX_C 20
#define NAME_LEN 16

enum { WHITE = 0, GRAY = 1, BLACK = 2 };   /* DFS colors */

/* Directed graph as an ADJACENCY MATRIX: adj[a][b] = 1 means a -> b
   ("a must be taken before b"). No linked lists. */
typedef struct {
    int n;
    char name[MAX_C][NAME_LEN];
    int adj[MAX_C][MAX_C];
} Graph;

/* Read courses.txt. Prints  UNKNOWN <line>  for every bad PRE line.
   Returns 1 = ok, 0 = cannot open, -1 = invalid header / course list.
   *edges = number of PRE lines that were accepted. */
int load_courses(const char *fname, Graph *g, int *edges);

/* Index of the course called name, or -1. */
int find_course(const Graph *g, const char *name);

/* Recursive DFS from u. color[] = WHITE/GRAY/BLACK.
   When u is finished (BLACK) write it to post[*count] and add 1 to *count.
   Returns 1 if a cycle is found (an edge to a GRAY course), else 0. */
int dfs_visit(const Graph *g, int u, int color[], int post[], int *count);

/* Fill order[0..n-1] with a valid study order. Returns 1, or 0 on a cycle. */
int topo_order(const Graph *g, int order[]);

/* Fewest semesters if you may take any number of courses per semester
   (= number of courses on the longest prerequisite chain). Graph has no cycle. */
int semesters(const Graph *g);

#endif
