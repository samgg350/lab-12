#include <stdio.h>
#include <string.h>
#include "network.h"

void net_init(Network *net) {
    /* TODO: no accounts, no edges (memset is fine) */
    (void)net;
}

int find_id(const Network *net, const char *name) {
    /* TODO: index of name, or -1 */
    (void)net;
    (void)name;
    return -1;
}

int get_id(Network *net, const char *name) {
    /* TODO: find it; if new, add it at index n (return -1 when MAX_ACC are used) */
    (void)net;
    (void)name;
    return -1;
}

void add_send(Network *net, int from, int to) {
    /* TODO */
    (void)net;
    (void)from;
    (void)to;
}

int bfs_path(const Network *net, int src, int dst, int path[]) {
    /* TODO: BFS with int queue[MAX_ACC], parent[], seen[]; scan v = 0 .. n-1 in order.
       Fill path[0..hops] from src to dst; return hops, or -1 if dst is not reachable. */
    (void)net;
    (void)src;
    (void)dst;
    (void)path;
    return -1;
}

int reach_count(const Network *net, int src) {
    /* TODO: DFS (array stack) or BFS: how many OTHER accounts can src reach? */
    (void)net;
    (void)src;
    return 0;
}

void print_path(const Network *net, const int path[], int hops) {
    /* TODO: Alice->Bro->Dana   (no spaces, no newline) */
    (void)net;
    (void)path;
    (void)hops;
}
