/*
 * ESE 124 - Exercise 12 - Q4: BroBank W12 - the transfer network, BFS (20 points)
 * Interview twin: "shortest path in an unweighted graph" + "reconstruct the path".
 *
 * Read transfers.txt line by line (skip empty lines):
 *   SEND A B   A sent money to B (edge A -> B). New names get the next index.
 *              A == B, or more than MAX_ACC accounts: INVALID <line>
 *   PATH A B   shortest chain from A to B:  PATH A->X->B HOPS=2
 *              not reachable: PATH A B NONE      a name never seen: PATH A B UNKNOWN
 *   REACH A    REACH A COUNT=<accounts A can reach, not counting A>   (unknown: REACH A UNKNOWN)
 *   anything else (also lower case): INVALID <line>
 * Tie rule: neighbors are checked in index order 0, 1, 2, ... (the account seen FIRST wins).
 * At the end: ACCOUNTS=<n>, SENDS=<accepted SEND lines>, QUERIES=<PATH + REACH lines>.
 * Missing file: Cannot open transfers.txt (return 1).   Arrays only - no linked lists.
 *
 * Expected output (see expected_output.txt):
 *     PATH Alice->Bro->Dana->Eli HOPS=3
 *     PATH Alice->Chen->Eli HOPS=2
 *     PATH Eli Alice NONE
 *     REACH Alice COUNT=4
 *     REACH Eli COUNT=0
 *     PATH Chen->Eli->Fay->Bro HOPS=3
 *     PATH Alice Zed UNKNOWN
 *     INVALID SEND Bro Bro
 *     REACH Fay COUNT=3
 *     PATH Dana HOPS=0
 *     ACCOUNTS=6
 *     SENDS=8
 *     QUERIES=9
 */
#include <stdio.h>
#include <string.h>
#include "network.h"

int main(void) {
    /* TODO. Tip: sscanf(line, "SEND %15s %15s %1s", a, b, extra) == 2 means exactly 2 names. */
    Network net;
    FILE *fp;
    char line[100];
    char a[NAME_LEN];
    char b[NAME_LEN];
    char extra[2];
    int path[MAX_ACC];
    int from, to, hops;
    int sends = 0;
    int queries = 0;

    /* open the file */
    fp = fopen("transfers.txt", "r");
    if (fp == NULL) {
        printf("Cannot open transfers.txt\n");
        return 1;
    }

    /* start with no accounts */
    net_init(&net);

    /* read every line */
    while (fgets(line, 100, fp) != NULL) {
        /* remove the line end */
        line[strcspn(line, "\r\n")] = '\0';

        /* skip empty lines */
        if (strlen(line) > 0) {

            /* SEND A B */
            if (sscanf(line, "SEND %15s %15s %1s", a, b, extra) == 2) {
                /* sending to yourself is not allowed */
                if (strcmp(a, b) == 0) {
                    printf("INVALID %s\n", line);
                } else {
                    from = get_id(&net, a);
                    to = get_id(&net, b);

                    /* -1 means the network is full */
                    if (from == -1 || to == -1) {
                        printf("INVALID %s\n", line);
                    } else {
                        add_send(&net, from, to);
                        sends++;
                    }
                }
            }

            /* PATH A B */
            else if (sscanf(line, "PATH %15s %15s %1s", a, b, extra) == 2) {
                queries++;
                from = find_id(&net, a);
                to = find_id(&net, b);

                if (from == -1 || to == -1) {
                    printf("PATH %s %s UNKNOWN\n", a, b);
                } else {
                    hops = bfs_path(&net, from, to, path);
                    if (hops == -1) {
                        printf("PATH %s %s NONE\n", a, b);
                    } else {
                        printf("PATH ");
                        print_path(&net, path, hops);
                        printf(" HOPS=%d\n", hops);
                    }
                }
            }

            /* REACH A */
            else if (sscanf(line, "REACH %15s %1s", a, extra) == 1) {
                queries++;
                from = find_id(&net, a);

                if (from == -1) {
                    printf("REACH %s UNKNOWN\n", a);
                } else {
                    printf("REACH %s COUNT=%d\n", a, reach_count(&net, from));
                }
            }

            /* anything else */
            else {
                printf("INVALID %s\n", line);
            }
        }
    }

    fclose(fp);

    printf("ACCOUNTS=%d\n", net.n);
    printf("SENDS=%d\n", sends);
    printf("QUERIES=%d\n", queries);
    return 0;
}
