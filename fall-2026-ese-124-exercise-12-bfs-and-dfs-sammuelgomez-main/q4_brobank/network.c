#include <stdio.h>
#include <string.h>
#include "network.h"

void net_init(Network *net) {
    /* TODO: no accounts, no edges (memset is fine) */
    memset(net, 0, sizeof *net);
}

int find_id(const Network *net, const char *name) {
    /* TODO: index of name, or -1 */
    for (int i = 0; i < net->n; i++) {
        if (strcmp(net->name[i], name) == 0) {
            return i;
        }
    }

    /* not found */
    return -1;
}

int get_id(Network *net, const char *name) {
    /* TODO: find it; if new, add it at index n (return -1 when MAX_ACC are used) */
    int id;

    /* the name is already in the network */
    id = find_id(net, name);
    if (id != -1) {
        return id;
    }

    /* no room for a new account */
    if (net->n == MAX_ACC) {
        return -1;
    }

    /* add the new name at index n */
    strcpy(net->name[net->n], name);
    net->n++;
    return net->n - 1;
}

void add_send(Network *net, int from, int to) {
    /* TODO */
    /* edge from -> to */
    net->adj[from][to] = 1;
}

int bfs_path(const Network *net, int src, int dst, int path[]) {
    /* TODO: BFS with int queue[MAX_ACC], parent[], seen[]; scan v = 0 .. n-1 in order.
       Fill path[0..hops] from src to dst; return hops, or -1 if dst is not reachable. */
    int queue[MAX_ACC];
    int seen[MAX_ACC];
    int parent[MAX_ACC];
    int back[MAX_ACC];
    int head = 0;
    int tail = 0;
    int u, v;
    int len;

    /* nobody is seen yet and nobody has a parent */
    for (int i = 0; i < net->n; i++) {
        seen[i] = 0;
        parent[i] = -1;
    }

    /* push the start and mark it seen */
    seen[src] = 1;
    queue[tail++] = src;

    /* BFS */
    while (head < tail) {
        u = queue[head++];

        /* check neighbors in order 0, 1, 2, ... */
        for (v = 0; v < net->n; v++) {
            if (net->adj[u][v] == 1 && seen[v] == 0) {
                /* mark seen when we push */
                seen[v] = 1;
                parent[v] = u;
                queue[tail++] = v;
            }
        }
    }

    /* we never reached the goal */
    if (seen[dst] == 0) {
        return -1;
    }

    /* walk parent back from the goal to the start */
    len = 0;
    v = dst;
    while (v != -1) {
        back[len] = v;
        len++;
        v = parent[v];
    }

    /* back is goal to start, so turn it around */
    for (int i = 0; i < len; i++) {
        path[i] = back[len - 1 - i];
    }

    /* hops is one less than the number of accounts on the path */
    return len - 1;
}

int reach_count(const Network *net, int src) {
    /* TODO: DFS (array stack) or BFS: how many OTHER accounts can src reach? */
    int queue[MAX_ACC];
    int seen[MAX_ACC];
    int head = 0;
    int tail = 0;
    int count = 0;
    int u;

    /* nobody is seen yet */
    for (int i = 0; i < net->n; i++) {
        seen[i] = 0;
    }

    /* push the start and mark it seen */
    seen[src] = 1;
    queue[tail++] = src;

    /* BFS */
    while (head < tail) {
        u = queue[head++];

        for (int v = 0; v < net->n; v++) {
            if (net->adj[u][v] == 1 && seen[v] == 0) {
                seen[v] = 1;
                queue[tail++] = v;

                /* one more account we can reach (src is never counted) */
                count++;
            }
        }
    }

    return count;
}

void print_path(const Network *net, const int path[], int hops) {
    /* TODO: Alice->Bro->Dana   (no spaces, no newline) */
    /* there are hops + 1 names on the path */
    for (int i = 0; i <= hops; i++) {
        /* put an arrow before every name but the first */
        if (i > 0) {
            printf("->");
        }
        printf("%s", net->name[path[i]]);
    }
}
