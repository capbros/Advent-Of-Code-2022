#include <stdio.h>
#include <string.h>
#define MAX_R 10

typedef struct{
    int n_elf;
    int cal;
} elf;

int get_cal_sum (FILE *input);
void change_max(elf cur, elf *max);

int main() {
    FILE *input;
    elf cur, max;

    input = fopen("input.txt", "r");

    if (input != NULL) {
        cur.n_elf = 1;
        max.cal = 0;
        while (!feof(input)) {
            cur.cal = get_cal_sum(input);
            change_max(cur, &max);
            cur.n_elf++;
        }
        printf("\n\nThe elf with the most calories is elf number %d", max.n_elf);
        printf("\nTheir total amount of calories is %d\n\n", max.cal);
        fclose(input);
    }
    else printf("\n\nErrore di apertura file\n\n");

    return 0;
}

int get_cal_sum (FILE *input) {
    int cur_cal, cal_sum = 0, digits, i;
    char row[MAX_R + 1];

    fgets(row, MAX_R + 1, input);
    while (row[0] != '\n' && !(feof(input))) {
        cur_cal = 0;
        digits = strlen(row) - 1;
        for (i = 0; i < digits; i++) {
            cur_cal = cur_cal*10 + (row[i] - '0');
        }
        cal_sum += cur_cal;
        fgets(row, MAX_R + 1, input);
    }
    return cal_sum;
}

void change_max(elf cur, elf *max) {
    if (cur.cal > max->cal) {
        max->cal = cur.cal;
        max->n_elf = cur.n_elf;
    }
}