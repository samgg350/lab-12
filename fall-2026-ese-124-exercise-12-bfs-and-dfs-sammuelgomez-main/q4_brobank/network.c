#include <stdio.h>
#include <string.h>
#include "network.h"

void net_init(Network *net) {
    /* TODO: no accounts, no edges (memset is fine) */
    memset(net, 0, sizeof *net);
}

int find_id(const Network *net, const char *name) {
    /* TODO: index of name, or -1 */
    for (int i = 0; i < net->n; i++)
        if (strcmp(net->name[i], name) == 0)
            return i;
    return -1;
}

int get_id(Network *net, const char *name) {
    /* TODO: find it; if new, add it at index n (return -1 when MAX_ACC are used) */
    int id = find_id(net, name);
    if (id != -1)
        return id;                      /* already known */
    if (net->n == MAX_ACC)
        return -1;                      /* no room for a new account */
    strcpy(net->name[net->n], name);    /* the new account gets index n */
    net->n++;
    return net->n - 1;
}

void add_send(Network *net, int from, int to) {
    /* TODO */
    net->adj[from][to] = 1;             /* edge from -> to */
}

int bfs_path(const Network *net, int src, int dst, int path[]) {
    /* TODO: BFS with int queue[MAX_ACC], parent[], seen[]; scan v = 0 .. n-1 in order.
       Fill path[0..hops] from src to dst; return hops, or -1 if dst is not reachable. */
    int queue[MAX_ACC], parent[MAX_ACC];
    int seen[MAX_ACC] = {0};
    int head = 0, tail = 0;
    for (int i = 0; i < net->n; i++)
        parent[i] = -1;                 /* -1 = no parent yet */

    int found = 0;
    seen[src] = 1;                      /* mark seen when we PUSH */
    queue[tail++] = src;
    while (head < tail) {               /* while the queue is not empty */
        int u = queue[head++];
        if (u == dst) {                 /* check the goal right after the pop */
            found = 1;
            break;
        }
        for (int v = 0; v < net->n; v++) {          /* v = 0, 1, 2, ... in order */
            if (net->adj[u][v] == 1 && seen[v] == 0) {
                seen[v] = 1;
                parent[v] = u;
                queue[tail++] = v;
            }
        }
    }
    if (found == 0)
        return -1;                      /* dst is not reachable */

    /* walk parent[] back from the goal: dst, ..., src */
    int back[MAX_ACC];
    int len = 0, v = dst;
    while (v != -1) {
        back[len++] = v;
        v = parent[v];
    }

    /* turn it around so path goes src -> dst */
    for (int i = 0; i < len; i++)
        path[i] = back[len - 1 - i];
    return len - 1;                     /* hops = names on the path - 1 */
}

int reach_count(const Network *net, int src) {
    /* TODO: DFS (array stack) or BFS: how many OTHER accounts can src reach? */
    int queue[MAX_ACC];
    int seen[MAX_ACC] = {0};
    int head = 0, tail = 0, count = 0;

    seen[src] = 1;                      /* src is never counted */
    queue[tail++] = src;
    while (head < tail) {
        int u = queue[head++];
        for (int v = 0; v < net->n; v++) {
            if (net->adj[u][v] == 1 && seen[v] == 0) {
                seen[v] = 1;
                queue[tail++] = v;
                count++;                /* one more account src can reach */
            }
        }
    }
    return count;
}

void print_path(const Network *net, const int path[], int hops) {
    /* TODO: Alice->Bro->Dana   (no spaces, no newline) */
    for (int i = 0; i <= hops; i++) {   /* hops + 1 names */
        if (i > 0)
            printf("->");               /* an arrow between names */
        printf("%s", net->name[path[i]]);
    }
}
