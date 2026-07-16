#include "headers/func.h"

int main() {
    printf("\n\n");

    //Opening the input file
    FILE *input;
    input = fopen("input/input.txt", "r");
    if (input == NULL) {
        printf("Error when trying to open the input file\nClosing program...\n\n");
        return 1;
    }

    //Reading the input file
    char line[LEN];
    pos_t sensors[LINES];
    int ranges[LINES];
    int n;
    for (n = 0; fgets(line, LEN, input) != NULL && line[0] != '\n'; n++) {   
        //Getting the position of current sensor and beacon
        pos_t beacon;
        get_pos(line, &sensors[n], &beacon);
        ranges[n] = dist(sensors[n], beacon);
    }

    //Finding the only possible position of the distress signal
    pos_t distress;
    distress = get_distress(sensors, ranges, n);

    print_tuningf(distress);

    return 0;
}