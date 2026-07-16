#include <stdio.h>
#include <string.h>
#define MAX 100

int getRepPriority (char row[], int len);
char findRep (char row[], int len);
int convertToPriority (char curr);

void main() {
    FILE *in;
    char row[MAX + 1];
    int total = 0, len;
    fpos_t pos;

    in = fopen("input.txt", "r");

    if (in == NULL) printf("Errore di apertura");
    else {
        while (fgets(row, MAX + 1, in) != NULL) {
            fgetpos(in, &pos);
            len = strlen(row) - 1;
            if (row[len] != '\n') len++;
            total += getRepPriority(row, len);
        }
        printf("The total is %d\n", total);
        fclose(in);
    }
}

int convertToPriority (char curr) {
    int priority;
    if (curr >= 'A' && curr <= 'Z')
        priority = curr - 'A' + 27;
    else priority = curr - 'a' + 1;
    return priority;
}

char findRep (char row[], int len) {
    int i, j;
    for (i = 0; i < len/2; i++) {
        for (j = len/2; j < len; j++) {
            if (row[i] == row[j]) return row[i];
        }
    }
    return '\0';
}

int getRepPriority (char row[], int len) {
    int priority;
    priority = convertToPriority(findRep(row, len));
    return priority;
}