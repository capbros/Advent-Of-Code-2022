#include <stdio.h>
#include <string.h>
#define MAX 100

int getRepPriority (FILE *);
char findRep (char *, char *, char *);
int convertToPriority (char curr);

void main() {
    FILE *in;
    int total = 0;

    in = fopen("input.txt", "r");

    if (in == NULL) printf("Errore di apertura");
    else {
        while (!feof(in)) {
            total += getRepPriority(in);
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

char findRep (char r1[], char r2[], char r3[]) {
    int i, j, k;
    for (i = 0; r1[i] != '\n'; i++) {
        for (j = 0; r2[j] != '\n'; j++) {
            for (k = 0; r3[k] != '\n'; k++) {
                if (r1[i] == r2[j] && r1[i] == r3[k]) return r1[i];
            }
        }
    }
    return '\0';
}

int getRepPriority (FILE *in) {
    char r1[MAX + 1], r2[MAX + 1], r3[MAX + 1];
    int priority;
    if (fgets(r1, MAX + 1, in) != NULL && fgets(r2, MAX + 1, in) != NULL && fgets(r3, MAX + 1, in) != NULL) {
        priority = convertToPriority(findRep(r1, r2, r3));
        return priority;
    }
    return 0;
}