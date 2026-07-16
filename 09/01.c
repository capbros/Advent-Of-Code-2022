#include <stdio.h>
#include "headers\func.h"

void main() {
    FILE *in;
    char row[MAX];
    pos_t currmove, posH, posT;
    ls_t Tvisited = NULL;
    int n_visited;

    //initialization
    posH.x = 0;
    posH.y = 0;
    posT.x = 0;
    posT.y = 0;

    Tvisited = addel(posT);

    in = fopen("input.txt", "r");

    if (in != NULL) {
        while (fgets(row, MAX, in) != NULL) {
            currmove = getmove(row);
            posT = move(currmove, posH, posT, Tvisited);
            posH.x = posH.x + currmove.x;
            posH.y = posH.y + currmove.y;
        }

        n_visited = sizeofls(Tvisited);
        printf("%d\n", n_visited);
        fclose(in);
    }
}