#include "headers/func.h"

int main() {
    printf("\n\n");


    //Opening the input file
    FILE *input;
    input = fopen("input/input.txt", "r");
    if (input == NULL) {
        printf("Error when trying to open the input file\n\n");
        return 1;
    }

    //Creating and initializing the cave grid
    char cave[WIDTH][HEIGHT];
    init_cave(cave);

    //Declaring the grid edges
    point_t max = {
        .x = 0,
        .y = 0,
    };
    point_t min = {
        .x = 0,
        .y = 0,
    };

    //Reading the input file and updating the grid (also getting the grid edges)
    {
        char line[LEN];
        while (fgets(line, LEN, input) != NULL) {
            point_t path[MAX];
            init_path(path);
            new_path(path, line);

            point_t tmp_max = get_max(path);
            point_t tmp_min = get_min(path);

            if (tmp_max.y > max.y) max.y = tmp_max.y;

            update_cave(cave, path);
        }
    }
    optimize_edges(&min, &max);
    add_floor(cave, max.y);

    print_cave(cave, min, max);

    //Processing the sand fall and getting the total units requested
    int total = get_total2(cave);
    print_cave(cave, min, max);
    printf("The total number of sand units that deposited is %d", total);

    return 0;
}