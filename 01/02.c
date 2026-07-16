#include <stdio.h>
#include <string.h>
#define MAX_R 10

typedef struct{
    int n_elf;
    int cal;
} elf;

//calculate the calories sum of current elf
int get_cal_sum (FILE *input);
//update the max values
void change_max(elf cur, elf *max1, elf *max2, elf *max3);

int main() {
    FILE *input;
    elf cur, max1, max2, max3;

    input = fopen("input.txt", "r");

    if (input != NULL) {
        //struct initialization
        cur.n_elf = 1;
        max1.cal = 0;
        max2.cal = 0;
        max3.cal = 0;

        //file scan and search for max values
        while (!feof(input)) {
            cur.cal = get_cal_sum(input);
            change_max(cur, &max1, &max2, &max3);
            cur.n_elf++;
        }
        printf("\n\nThe first 3 elves with the most calories are elf number %d, %d and %d", 
                max1.n_elf, max2.n_elf, max3.n_elf);
        printf("\nTheir amount of calories are %d, %d and %d", max1.cal, max2.cal, max3.cal);
        printf("\nTheir total amount of calories is %d\n\n", max1.cal + max2.cal + max3.cal);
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

void change_max(elf cur, elf *max1, elf *max2, elf *max3) {
    if (cur.cal > max3->cal) {
        if (cur.cal > max2->cal) {
            max3->cal = max2->cal;
            max3->n_elf = max2->n_elf;
            if (cur.cal > max1->cal) {
                max2->cal = max1->cal;
                max2->n_elf = max1->n_elf;
                max1->cal = cur.cal;
                max1->n_elf = cur.n_elf;
            }
            else {
                max2->cal = cur.cal;
                max2->n_elf = cur.n_elf;
            }
        }
        else {
            max3->cal = cur.cal;
            max3->n_elf = cur.n_elf;
        }
    }
}