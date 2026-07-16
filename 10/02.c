#include <stdio.h>
#include "headers\func.h"
#include "headers\types.h"

void main() {
    FILE *input;
    char row[MAX]; char screen[6][40];
    char *crt;
    int x = 1, i, j;
    int cycle, op, add, op_in_prog = 0;

    crt = screen[0];

    input = fopen("input.txt", "r");

    if (input != NULL) {
        cycle=1;
        for (i=0; i<6; i++) {
            for (j=0; j<40; j++) {

                if (abs(x-j) <= 1) *crt = '#';      //drawpxl(x, j, crt);
                else *crt = '.';
                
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

                crt++;
                cycle++;
            }
        }

        for (i=0; i<6; i++) {
            printf("\n");
            for(j=0; j<40;j++) {
                putchar(screen[i][j]);
            }
        }

        fclose(input);
    }
}