#ifndef NETWORK_H
#define NETWORK_H

#define MAX_ACC 30
#define NAME_LEN 16

/* Who has sent money to whom: adj[a][b] = 1 means a sent to b (directed).
   Accounts get index 0, 1, 2, ... in the order their names first appear. */
typedef struct {
    int n;
    char name[MAX_ACC][NAME_LEN];
    int adj[MAX_ACC][MAX_ACC];
} Network;

/* TODO: add the prototype of EVERY function in network.c here:
     net_init, find_id, get_id, add_send, bfs_path, reach_count, print_path
   (copy each first line from network.c and end it with ';') */
void net_init(Network *net);
int find_id(const Network *net, const char *name);
int get_id(Network *net, const char *name);
void add_send(Network *net, int from, int to);
int bfs_path(const Network *net, int src, int dst, int path[]);
int reach_count(const Network *net, int src);
void print_path(const Network *net, const int path[], int hops);

#endif
