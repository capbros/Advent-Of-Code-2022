#include <stdio.h>
#define LEN 14

int readbuffer(FILE *, char *, int *);

void main() {
    FILE *input;
    char seq[LEN];
    int i, found = 0, last = 0, nchar;

    input = fopen ("input.txt", "r");
    for (i = 0; i < LEN; i++) seq[i] = '.';

    if (input != NULL) {
        for (i = 0; found == 0 && !feof(input); i++) {
            found = readbuffer(input, seq, &last);
            if (found == 1) 
                nchar = i + 1;
        }
        printf("Number of read characters: %d\n", nchar);

        fclose(input);
    }
}


int readbuffer(FILE *input, char seq[], int *last) {
    int i;
    int firstvalid;
    seq[*last] = fgetc(input);
    for (i = *last - 1; i >= 0; i--) {
        if (seq[i] == seq[*last]) {
            firstvalid = i + 1;
            for (i = 0; i < LEN - firstvalid; i++){
                seq[i] = seq[i + firstvalid];
            }
            *last = *last - firstvalid + 1;
            return 0;
        }
    }
    (*last)++;
    if (*last == LEN) return 1;
    return 0;
}