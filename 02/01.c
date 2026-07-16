#include <stdio.h>

#define MAX_R 5

int getRoundScore(char *);
int getRoundRes(int, int);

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
    int playerShape, opponentShape, roundScore;

    opponentShape = round[0] - 'A' + 1;
    playerShape = round[2] - 'X' + 1;

    roundScore = getRoundRes(opponentShape, playerShape) + playerShape;
    return roundScore;
}

int getRoundRes (int opp, int pl) {
    int diff;
    diff = pl - opp;
    if (diff == -1 || diff == 2) return 0;
    if (diff == 0) return 3;
    return 6;
}