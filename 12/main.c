#include <stdio.h>
#include "headers/functions.h"

int main() {
    printf("\n\n");


    //Opening of the input file
    FILE *input;
    input = fopen("input/input.txt", "r");
    //error check
    if (input == NULL) {
        printf("Couldn't open the file \"input/input.txt\"\n");
        return 1;
    }


    //Reading of the map
    map_t map;
    {
        int i, j;
        char c = fgetc(input);
        for (i = 0; c != EOF; i++) {
            for (j = 0; c != '\n' && c != EOF; j++) {
                map.matrix[i][j] = c;
                c = fgetc(input);
            }
            c = fgetc(input);
        }
        map.max.x = j;
        map.max.y = i;
    }
    //Debug
    show_map(map);
    printf("Bounds: x = %d, y = %d\n", map.max.x, map.max.y);


    //Finding start and end points
    point_t start;
    start = find(map, 'S');
    map.matrix[start.y][start.x] = 'a';
    //Debug
    printf("Start: (%d, %d)\n", start.x, start.y);

    point_t end;
    end = find(map, 'E');
    map.matrix[end.y][end.x] = 'z';
    //Debug
    printf("End: (%d, %d)\n\n", end.x, end.y);

    //Creating the algorithm table and the spanning tree
    table_t table;
    tree_t tree;

    //Defining the minimum amount of steps
    int min = INF;

    for (int i = 0; i < map.max.y; i++) {
        for (int j = 0; j < map.max.x; j++) {
            if (map.matrix[i][j] == 'a') {
                start.x = j;
                start.y = i;

                printf("Starting point: (%d, %d)\n\n", start.x, start.y);

                //Initializing the Dijkstra algorithm table
                init_table(&table, map.max, start);

                //Initializing the spanning tree
                init_tree(&tree, map.max, start);

                //Finding the Minimum Spanning Tree (MST)
                calc_mst(&map, &table, &tree, start, end);

                if (table.matrix[end.y][end.x].dist < min) {
                    min = table.matrix[end.y][end.x].dist;
                }
            }
        }
    }

    printf("The amount of steps required is: %d", min);

    return 0;
}