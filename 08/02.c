#include <stdio.h>
#define MAX 150

int getmaxscore(char grid[][MAX], int width, int height, int maxscore);
int chartoint(char c);


void main() {
    FILE *input;
    char grid[MAX][MAX];
    int i, width, height;
    int currtree, maxscore = 0;

    input = fopen("input.txt", "r");

    if (input != NULL) {
        for (i = 0; fgets(grid[i], MAX + 2, input) != NULL && grid[i][0] != '\n'; i++);
        height = i;
        for (i = 0; grid[0][i] != '\n'; i++);
        width = i;

        maxscore = getmaxscore(grid, width, height, maxscore);

        printf("%d\n", maxscore);
        fclose(input);

    }
}

int getmaxscore(char grid[][MAX], int width, int height, int maxscore) {
    int i, j, k;
    int down, up, left, right;
    int stop;
    int currtree, currmax;

    for (i = 0; i < height; i++) {
        for (j = 0; j < height; j++) {
            currtree = chartoint(grid[i][j]);
            stop = 0;
            for (k = i + 1; k < height && !stop; k++) 
                if (currtree <= chartoint(grid[k][j])) 
                    stop = 1;
            down = k - i - 1;
            stop = 0;
            for (k = i - 1; k >= 0 && !stop; k--) 
                if (currtree <= chartoint(grid[k][j]))
                    stop = 1;
            up = i - k - 1;
            stop = 0;
            for (k = j + 1; k < width && !stop; k++) 
                if (currtree <= chartoint(grid[i][k]))
                    stop = 1;
            right = k - j - 1;
            stop = 0;
            for (k = j - 1; k >= 0 && !stop; k--)
                if (currtree <= chartoint(grid[i][k]))
                    stop = 1;
            left = j - k - 1;

            currmax = down*up*right*left;
            if (currmax > maxscore) maxscore = currmax;
        }
    }
    return maxscore;
}

int chartoint(char c) {
    int n;
    n = c - '0';
    return n;
}