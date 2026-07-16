#include <stdio.h>
#include <stdlib.h>
#include "headers\dir.h"

void main() {
    FILE *input;
    char row[MAX];
    list_t maindir = NULL, currdir = NULL;
    int sum = 0, spaceneed, deldir;

    input = fopen("input.txt", "r");

    if (input != NULL) {
        fgets(row, MAX, input);
        maindir = mkmaindir();
        currdir = maindir;

        fgets(row, MAX, input);
        while (!feof(input)) {
            currdir = dobashop(row, currdir, input);
        }
        sum = getsum(maindir);
        spaceneed = systemspace - (diskspace - sum);
        deldir = getdelsum(maindir, spaceneed, sum);
        printf("We will delete a folder the size of %d\n", deldir);
        fclose(input);
    }
}