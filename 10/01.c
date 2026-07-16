#include <stdio.h>
#include "headers\func.h"
#include "headers\types.h"

void main() {
    FILE *input;
    char row[MAX];
    int x = 1, sig_stren, sig_stren_sum = 0;
    int cycle, op, add;
    int op_in_prog = 0;

    input = fopen("input.txt", "r");

    if (input != NULL) {
        for (cycle = 1; !feof(input) && cycle <= 220; cycle++) {
            if ((cycle - 20)%40 == 0) {
                sig_stren = cycle * x;
                sig_stren_sum += sig_stren;
            }
            if (!op_in_prog) {
                if (fgets(row, MAX, input) != NULL) {
                    op = checkop(row);
                    if (op) {
                        op_in_prog = 1;
                        add = checkadd(row + 5);
                    }
                }
            }
            else {
                op_in_prog = 0;
                x += add;
            }
        }
        printf("%d\n", sig_stren_sum);
        fclose(input);
    }
}