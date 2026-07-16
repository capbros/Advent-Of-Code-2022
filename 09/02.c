#include <stdio.h>
#include "headers\func.h"

void main() {
    pos_t rope[10], currmove;
    ls_t visited;
    FILE *in;
    int i, n_visited;
    char row[MAX];
    
    for (i = 0; i < 10; i++) {
        rope[i].x = 0;
        rope[i].y = 0;
    }

    visited = addel(rope[9]);

    in = fopen("input.txt", "r");

    if (in != NULL) {
        while (fgets(row, MAX, in) != NULL) {
            currmove = getmove(row);
            moverope(currmove, rope, visited);
        }

        n_visited = sizeofls(visited);
        printf("%d\n", n_visited);
        fclose(in);
    }
}