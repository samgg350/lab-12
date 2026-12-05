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
    printf("TODO: Q4\n");
    return 0;
}
