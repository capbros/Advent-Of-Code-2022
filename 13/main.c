#include "headers/functions.h"


int main() {
    printf("\n\n");

    //Opening the input file
    FILE *input;
    input = fopen("input/input.txt", "r");
    if (input == NULL) {
        printf("Error occurred while opening the file \"input/input.txt\"\n");
        return 1;
    }

    char line1[MAXL] = "[[2]]";
    char line2[MAXL] = "[[6]]";

    node_t *packets[PACKETS];

    int decode1 = 1;
    int decode2 = 2;

    char *cursor;
    cursor = &(line1[1]);
    packets[0] = get_nodes(&cursor);
    cursor = &(line2[1]);
    packets[1] = get_nodes(&cursor);

    int max;
    {
        int i;
        for (i = 2; fgets(line1, MAXL, input); i++) {
            cursor = &(line1[1]);
            packets[i] = get_nodes(&cursor);
            i++;

            fgets(line2, MAXL, input);
            cursor = &(line2[1]);
            packets[i] = get_nodes(&cursor);

            fgets(line1, MAXL, input);
        }
        max = i;
    }

    for (int i = 0; i < max; i++) {
        for (int j = i + 1; j < max; j++) {
            int res = compare(packets[i], packets[j]);
            if (res == -1)
                printf("Something went wrong when comparing\n");
            else if (res == 0) {
                if ((i+1) == decode1)
                    decode1 = j+1;
                else if ((j+1) == decode1)
                    decode1 = i+1;

                if ((i+1) == decode2)
                    decode2 = j+1;
                else if ((j+1) == decode2)
                    decode2 = i+1;

                swap_lists(&(packets[i]), &(packets[j]));
            }
        }
    }

    for (int i = 0; i < max; i++) {
        print_list(packets[i]);
        printf("\n");
    }

    printf("The decoder key is %d x %d = %d", decode1, decode2, decode1 * decode2);

    return 0;
}