#include <stdio.h>

#define MAX_R 5

int getRoundScore(char *);
int getPlayerShape(int, int);

void main() {
    FILE *in;
    int total = 0;
    char round[MAX_R];

    in = fopen("input.txt", "r");

    if (in != NULL) {
        fgets(round, MAX_R, in);
        while (!feof(in)) {
            if (round[0] <= 'C' && round[0] >= 'A') {
                total += getRoundScore(round);
            }
            fgets(round, MAX_R, in);
        }
        printf("Your total score would be %d\n", total);
    }
}

int getRoundScore(char round[]) {
    int roundRes, opponentShape, roundScore;

    opponentShape = round[0] - 'A' + 1;
    roundRes = (round[2] - 'X') * 3;

    roundScore = roundRes + getPlayerShape(opponentShape, roundRes);
    return roundScore;
}

int getPlayerShape (int opp, int res) {
    int playerShape;
    if (res == 0) {
        playerShape = opp - 1;
        if (playerShape < 1) playerShape += 3;
    }
    else if (res == 3) {
        playerShape = opp;
    }
    else {
        playerShape = opp + 1;
        if (playerShape > 3) playerShape -=3;
    }
    return playerShape;
}