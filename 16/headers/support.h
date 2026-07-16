#include <stdio.h>
#include <stdlib.h>
#include <string.h>


//Constants

#define TIME 30
#define LINELEN 70
#define LINES 60
#define NEIGHBOURS 5
#define NAMELEN 2



//Types

typedef struct node {
    char name[NAMELEN + 1];
    int f_rate;
    int open;
    struct node *neighb[NEIGHBOURS];
} valve_t;

typedef struct {
    valve_t *prev;
    int dist;
    int added;
} path_t;



//Function declarations

valve_t *get_valve(char line[LINELEN]);
valve_t *new_valve();
valve_t *find_valve(char name[NAMELEN + 1], valve_t *valves[LINES]);
valve_t *get_map(char start[NAMELEN + 1], valve_t *valves[LINES]);

int same_name(char n1[NAMELEN + 1], char n2[NAMELEN + 1]);

void init_valves(valve_t *valves[LINES]);

int init_table(valve_t *start, path_t table[LINES], valve_t *valves[LINES]);
void find_shortest_path(valve_t *current, path_t table[LINES], valve_t *valves[LINES]);


//Function definitions

valve_t *get_valve(char line[LINELEN]) {
    valve_t *valve = new_valve();
    if (valve == NULL) return NULL;

    sscanf_s(line, "Valve %2s has flow rate=%d;", valve->name, 3, &(valve->f_rate));

    char *current = line;
    while (*current != ';') current++;
    while (*current < 'A' || *current > 'Z') current++;

    for (int i = 0; *current != '\n' && *current != '\0'; i++) {
        valve->neighb[i] = new_valve();
        valve_t *neighbour = valve->neighb[i];
        if (neighbour == NULL) return NULL;
        for (int j = 0; j < 2; j++, current++)
            neighbour->name[j] = *current;
        neighbour->name[2] = '\0';
        if (*current == ',') current += 2;
    }
    return valve;
}

valve_t *new_valve() {
    valve_t *new = (valve_t *) malloc(sizeof(valve_t));
    new->open = 0;
    if (new != NULL) {
        for (int i = 0; i < NEIGHBOURS; i++)
            new->neighb[i] = NULL;
    }
    return new;
}

valve_t *find_valve(char name[NAMELEN + 1], valve_t *valves[LINES]) {
    for (int i = 0; valves[i] != NULL && i < LINES; i++)
        if (same_name(name, valves[i]->name)) 
            return valves[i];
    return NULL;
}

valve_t *get_map(char start[NAMELEN + 1], valve_t *valves[LINES]) {
    valve_t *map = NULL;
    for (int i = 0; i < LINES && valves[i] != NULL; i++) {
        if (same_name(valves[i]->name, start))
            map = valves[i];
        valve_t **current = valves[i]->neighb;
        for (int j = 0; j < NEIGHBOURS && *current != NULL; j++) {
            valve_t *next = find_valve((*current)->name, valves);
            if (next == NULL) return NULL;
            free(*current);
            *current = next;
            current++;
        }
    }
    return map;
}

int same_name(char n1[NAMELEN + 1], char n2[NAMELEN + 1]) {
    for (int i = 0; i < NAMELEN; i++)
        if (n1[i] != n2[i]) return 0;
    return 1;
}

void init_valves(valve_t *valves[LINES]) {
    for (int i = 0; i < LINES; i++)
        valves[i] = NULL;
}

int init_table(valve_t *start, path_t table[LINES], valve_t *valves[LINES]) {
    int i;
    for (i = 0; i < LINES && valves[i] != NULL; i++) {
        if (valves[i] == start) {
            table[i].dist = 0;
            table[i].prev = start;
            table[i].added = 1;
        }
        else {
            table[i].dist = LINES;
            table[i].prev = NULL;
            table[i].added = 0;
        }
    }
    return i;
}

int is_neighbour(valve_t *new, valve_t *current) {
    for (int i = 0; i < NEIGHBOURS && current->neighb[i] != NULL; i++) {
        if (new == current->neighb[i]) return 1;
    }
    return 0;
}

void find_shortest_path(valve_t *current, path_t table[LINES], valve_t *valves[LINES]) {
    int dist = 0;
    int n = init_table(current, table, valves);
    for (int i = 0; i < n - 1; i++) {
        int min = LINES;
        int closest_index;
        for (int j = 0; j < n; j++) {
            if (table[j].added == 0) {
                if (is_neighbour(valves[j], current)) {
                    int new_dist = dist + 1;
                    if (new_dist < table[j].dist) {
                        table[j].dist = new_dist;
                        table[j].prev = current;
                    }
                }
                if (table[j].dist < min) {
                    min = table[j].dist;
                    closest_index = j;
                }
            }
        }
        table[closest_index].added = 1;
        dist = table[closest_index].dist;
        current = valves[closest_index];
    }
}

int get_max_pressure(valve_t *current, valve_t *valves[LINES], int time) {
    path_t table[LINES];
    find_shortest_path(current, table, valves);

    if (time <= 0) return 0;

    int pressure = 0;
    if (current->f_rate > 0) {
        time -= 1;
        pressure += current->f_rate * time;
        current->open = 1;
    }

    if (time > 0) {
        int max = 0;
        for (int i = 0; i < LINES && valves[i] != NULL; i++) {
            if (valves[i]->f_rate > 0 && !(valves[i]->open)) {
                int current = get_max_pressure(valves[i], valves, time - table[i].dist);
                valves[i]->open = 0;
                if (current > max) max = current;
            }
        }
        pressure += max;
    }

    return pressure;
}