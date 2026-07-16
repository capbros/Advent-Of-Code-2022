#include <stdio.h>
#define MAX 100

int check_overlap(char r[]);
int convert_to_int (char **);
void get_extremes(char r[], int extr[]);


void main() {
    FILE *input;
    char r[MAX + 1];
    int n_overlap = 0;

    input = fopen("input.txt", "r");

    if (input == NULL) printf("Errore di apertura file\n");
    else {
        while (fgets(r, MAX + 1, input) != NULL) {
            n_overlap += check_overlap(r);
        }
        printf("Overlapping pairs = %d\n", n_overlap);
        fclose (input);
    }
}

int convert_to_int (char *s[]) {
    char * temp;
    int i, n = 0;
    for (i = 0; ((*s)[i] >= '0') && ((*s)[i] <= '9'); i++) {
        n = n*10 + ((*s)[i] - '0');
    }
    *s = &(*s)[i];
    return n;
}

void get_extremes (char r[], int extr[]) {
    int i;

    for (i = 0; i < 4; i++) {
        extr[i] = convert_to_int(&r);
        r++;
    }
}

int check_overlap (char r[]) {
    int extr[4];
    get_extremes (r, extr);
    
    if (((extr[0] >= extr[2]) && (extr[0] <= extr[3])) || ((extr[2] >= extr[0]) && (extr[2] <= extr[1]))) 
        return 1;

    return 0;
}