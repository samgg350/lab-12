/*
 * ESE 124 - Exercise 12 - Q2: Rotting Oranges - multi-source BFS (15 points)
 * Interview twin: "Rotting Oranges".
 *
 * BroBot left a crate of oranges in the CAD Lab fridge. crate.txt: "R C" (1..20), then R rows of
 * '0' (empty), '1' (fresh), '2' (rotten). Every minute, each rotten orange rots its fresh
 * neighbors UP / RIGHT / DOWN / LEFT. ALL rotten oranges spread at the same time.
 * Print FRESH=<n> and ROTTEN=<n> (at the start), then  MINUTE m ROTTED=k  for each minute
 * in which something rots, then FRESH_LEFT=<n> and TIME=<last minute>  (TIME=-1 if FRESH_LEFT > 0,
 * TIME=0 if nothing has to rot).
 * Missing file: Cannot open crate.txt     Bad file: Invalid crate     (both return 1)
 * Rules: rot_all uses YOUR array queue (q_push / q_pop). No linked lists.
 *
 * Expected output (see expected_output.txt):
 *     FRESH=17
 *     ROTTEN=3
 *     MINUTE 1 ROTTED=5
 *     MINUTE 2 ROTTED=6
 *     MINUTE 3 ROTTED=1
 *     MINUTE 4 ROTTED=1
 *     MINUTE 5 ROTTED=1
 *     MINUTE 6 ROTTED=1
 *     FRESH_LEFT=2
 *     TIME=-1
 */
#include <stdio.h>
#include "crate.h"

int main(void) {
    /* TODO */
    printf("TODO: Q2\n");
    return 0;
}
