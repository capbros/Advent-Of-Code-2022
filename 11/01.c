#include <stdio.h>
#include "headers\func.h"
#define RNDS 20
#define MNK_N 8

int main() 
{
    FILE *in;
    mnk_t mnk[MNK_N];
    int n_act[MNK_N];
    int max1 = 0, max2 = 0;
    int i, r;

    in = fopen("input.txt", "r");

    if (in != NULL) {
        //initialization of n_act[]
        for (i = 0; i < MNK_N; i++) n_act[i] = 0;

        //initialization of mnk[].obj[]
        for (i = 0; i < MNK_N; i++) 
            for (r = 0; r < MAXOBJ; r++) mnk[i].obj[r] = -1;

        //monkey memorization
        for (i = 0; i < MNK_N; i++)
            getmnk(in, &mnk[i]);
        fclose(in);

        //start of the throwing game
        for (r = 0; r < RNDS; r++) {
            for (i = 0; i < MNK_N; i++) {
                n_act[i] += domnkact(mnk, i);
            }
        }

        for (i = 0; i < MNK_N; i++) {
            if (n_act[i] > max1) {
                max2 = max1;
                max1 = n_act[i];
            }
            else if (n_act[i] > max2) max2 = n_act[i];
        }

        printf("SOL: %d\n", max1*max2);
    }
    return 0;
}