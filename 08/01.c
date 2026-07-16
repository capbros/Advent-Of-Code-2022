#include <stdio.h>
#define MAX 150

int chartoint(char);
int checkvisnum(char grid[][MAX], int width, int height);

void main() {
    FILE *input;
    char grid[MAX][MAX];
    int i, width, height;
    int currtree, n_invis = 0;

    input = fopen("input.txt", "r");

    if (input != NULL) {
        for (i = 0; fgets(grid[i], MAX + 2, input) != NULL && grid[i][0] != '\n'; i++);
        height = i;
        for (i = 0; grid[0][i] != '\n'; i++);
        width = i;

        n_invis = checkvisnum(grid, width, height);        

        printf("%d\n", n_invis);
        fclose(input);

    }
}

int chartoint(char c) {
    int n;
    n = c - '0';
    return n;
}
 
int checkvisnum(char grid[][MAX], int width, int height) {
    int i, j, k, vis, found;
    int currtree;
    int visnum = 0;

    
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            found = 0;
            currtree = chartoint(grid[i][j]);
            vis = 1;
            for (k = 0; k < j && !found; k++)
                if (currtree <= chartoint(grid[i][k])) vis = 0;
            if (vis) found = 1;
            vis = 1;
            for (k = 0; k < i && !found; k++) 
                if (currtree <= chartoint(grid[k][j])) vis = 0;
            if (vis) found = 1;
            vis = 1;
            for (k = j + 1; k < width && !found; k++) 
                if (currtree <= chartoint(grid[i][k])) vis = 0;
            if (vis) found = 1;
            vis = 1;
            for (k = i + 1; k < height && !found; k++) 
                if (currtree <= chartoint(grid[k][j])) vis = 0;
            if (vis) visnum++;
        }
    }

    return visnum;
}