#include <stdio.h>
#include <stdlib.h>
#include "data.h"


//OUTPUT
void show_map(map_t);
void show_table(table_t);
void show_tree(tree_t);

//SETUP
point_t find(map_t, char);
void init_table(table_t *, point_t, point_t);
void init_tree(tree_t *, point_t, point_t);

//ALGORITHM
void calc_mst(map_t *, table_t *, tree_t *, point_t, point_t);
void update_table(map_t *, table_t *, tree_t *, point_t);
point_t add_closest(table_t *, tree_t *);


//SUPPORT
int check_bounds(point_t, point_t);
int check_neighbour(map_t *, tree_t *, point_t, point_t);


void show_map(map_t map) {
    for (int i = 0; i < map.max.y; i++) {
        for (int j = 0; j < map.max.x; j++) {
            putchar(map.matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n\n");
}

void show_table(table_t table) {
    for (int i = 0; i < table.max.x; i++) {
        for (int j = 0; j < table.max.y; j++) {
            if (table.matrix[j][i].dist == INF) {
                printf("  inf, /   ");
            }
            else {
                printf("%2d,(%2d,%2d) ", 
                    table.matrix[j][i].dist,
                    table.matrix[j][i].prev.x,
                    table.matrix[j][i].prev.y);
            }
        }
        printf("\n");
    }
    printf("\n\n");
}

void show_tree(tree_t tree) {
    for (int i = 0; i < tree.max.y; i++) {
        for (int j = 0; j < tree.max.x; j++) {
            if (tree.matrix[i][j])
                printf("X");
            else
                printf("-");
        }
        printf("\n");
    }
    printf("\n\n");
}

point_t find(map_t map, char c) {
    point_t point = {
        .x = -1,
        .y = -1,
    };
    for (int i = 0; i < map.max.y; i++) {
        for (int j = 0; j < map.max.x; j++) {
            if (map.matrix[i][j] == c) {
                point.x = j;
                point.y = i;
                return point;
            }
        }
    }
    return point;
}

void init_table(table_t *table, point_t max, point_t start) {
    table->max = max;
    for (int i = 0; i < max.y; i++) {
        for (int j = 0; j < max.x; j++) {
            table->matrix[i][j].dist = INF;
        }
    }
    table->matrix[start.y][start.x].dist = 0;
    table->matrix[start.y][start.x].prev = start;
}

void init_tree(tree_t *tree, point_t max, point_t start) {
    tree->max = max;
    for (int i = 0; i < max.y; i++) {
        for (int j = 0; j < max.x; j++) {
            tree->matrix[i][j] = 0;
        }
    }
    tree->matrix[start.y][start.x] = 1;
}

void calc_mst(map_t *map, table_t *table, tree_t *tree, point_t latest, point_t end) {
    int max_iter = map->max.x * map->max.y - 1;
    for (int iter = 0; iter < max_iter; iter++) {
        update_table(map, table, tree, latest);
        latest = add_closest(table, tree);
        if (latest.x == end.x && latest.y == end.y) return;
    }
}

void  update_table(map_t *map, table_t *table, tree_t *tree, point_t point) {
    for (int d = -1; d <= 2; d++) {
        point_t neighbour;
        if (d % 2) {
            neighbour.x = point.x + d;
            neighbour.y = point.y;
        }
        else {
            neighbour.x = point.x;
            neighbour.y = point.y + d - 1;
        }

        if (check_neighbour(map, tree, point, neighbour) && 
            table->matrix[neighbour.y][neighbour.x].dist > table->matrix[point.y][point.x].dist + 1)
        {
            table->matrix[neighbour.y][neighbour.x].dist = table->matrix[point.y][point.x].dist + 1;
            table->matrix[neighbour.y][neighbour.x].prev = point;
        }
    }
}

point_t add_closest(table_t *table, tree_t *tree) {
    point_t closest;
    int min = INF;
    for (int i = 0; i < table->max.y; i++) {
        for (int j = 0; j < table->max.x; j++) {
            if (!(tree->matrix[i][j]) && table->matrix[i][j].dist < min) {
                closest.x = j;
                closest.y = i;
                min = table->matrix[i][j].dist;
            }
        }
    }
    tree->matrix[closest.y][closest.x] = 1;
    return closest;
}


int check_bounds(point_t point, point_t max) {
    if (point.x >= 0 && point.x < max.x && 
        point.y >= 0 && point.y < max.y)
        return 1;
    return 0;
}

int check_neighbour(map_t *map, tree_t *tree, point_t point, point_t neighbour) {
    if (check_bounds(neighbour, map->max) && 
        !(tree->matrix[neighbour.y][neighbour.x]) && 
        map->matrix[neighbour.y][neighbour.x] - map->matrix[point.y][point.x] <= 1)
        return 1;
    return 0;
}