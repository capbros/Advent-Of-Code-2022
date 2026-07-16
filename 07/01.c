#include <stdio.h>
#include <stdlib.h>
#include "headers\dir.h"

void main() {
    FILE *input;
    char row[MAX];
    list_t maindir = NULL, currdir = NULL;
    int sum = 0;

    input = fopen("input.txt", "r");

    if (input != NULL) {
        fgets(row, MAX, input);
        maindir = mkmaindir();
        currdir = maindir;

        fgets(row, MAX, input);
        while (!feof(input)) {
            currdir = dobashop(row, currdir, input);
        }
        sum = getsumtot(maindir);
        printf("The total is %d\n", sum);
        fclose(input);
    }
}