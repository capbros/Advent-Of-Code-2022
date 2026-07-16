#include <stdio.h>
#include <string.h>

//Constants
#define TIME 26
#define NAMELEN 2
#define MAXNEXT 10
#define MAXVALVES 60
#define LINELEN 80
#define START "AA"

//Type definitions
typedef struct valve {
    char name[NAMELEN + 1];
    int f_rate;
    int open;
    struct {
        char name[NAMELEN + 1];
        struct valve *ptr;
    } next[MAXNEXT];
} valve_t;

//Function declarations
FILE *open_input();
void error(char *type);
valve_t *find_valve(char name[NAMELEN + 1], valve_t valve_list[MAXVALVES], int valves_n);
int get_max(valve_t valve_list[MAXVALVES], int valves_n, valve_t *pos1, valve_t *pos2, int time1, int time2);
int find_shortest_path (valve_t *dest, valve_t *pos, valve_t valve_list[MAXVALVES], int valves_n);
int valid_valve(valve_t *valve);

//MAIN
int main() {
    FILE *input;

    //Opening the input file
    input = open_input();
    if (input == NULL) {
        error("Couldn't open the input file");
        return 1;
    }
    
    //Saving the valves
    valve_t valve_list[MAXVALVES];
    int valves_n;
    {
        char line[LINELEN];
        int i;
        for (i = 0; fgets(line, LINELEN, input) != NULL; i++) {
            int char_n;
            sscanf(line, "Valve %2s has flow rate=%d; tunnel%*c lead%*c to valve%*c%n", 
                valve_list[i].name, &valve_list[i].f_rate, &char_n);
            char *curr = line + char_n;
            int j;
            for (j = 0; sscanf(curr, "%2s%n", valve_list[i].next[j].name, &char_n) > 0; j++) {
                curr += char_n;
                if (*curr == ',') curr++;
            }
            while (j < MAXNEXT) {
                strcpy(valve_list[i].next[j].name, "");
                j++;
            }
            valve_list[i].open = 0;
        }
        valves_n = i;
    }
    fclose(input);

    //Initializing the starting positions
    valve_t *pos1, *pos2;
    pos1 = pos2 = find_valve(START, valve_list, valves_n);
    if (pos1 == NULL || pos2 == NULL) {
        error("Couldn't find the desired valve");
        return 1;
    }

    //Connecting all the valves
    for (int i = 0; i < valves_n; i++) {
        int j;
        for (j = 0; strcmp(valve_list[i].next[j].name, "") != 0; j++) {
            valve_t *tmp = find_valve(valve_list[i].next[j].name, valve_list, valves_n);
            if (tmp == NULL) {
                error("Couldn't find the desired valve");
                return 1;
            }
            valve_list[i].next[j].ptr = tmp;
        }
        for (; j < MAXNEXT; j++) {
            valve_list[i].next[j].ptr = NULL;
        }
    }

    //Finding the maximum amount of pressure we can release
    int max_pressure = get_max(valve_list, valves_n, pos1, pos2, TIME, TIME);

    printf("The maximum amount of pressure we can release is %d\n\n", max_pressure);

    return 0;
}


//Function definitions
FILE *open_input() {
    char ans;
    printf("Example (0) or true input file (1)?\n");
    ans = getchar();
    if (ans == '0')
        return fopen("../input_example.txt", "r");
    else if (ans == '1')
        return fopen("../input.txt", "r");
    else
        return NULL;
}

void error(char *type) {
    printf("An error has occured (%s)\n"
        "Closing the program...\n\n", type);
}

valve_t *find_valve(char name[NAMELEN + 1], valve_t valve_list[MAXVALVES], int valves_n) {
    for (int i = 0; i < valves_n; i++) {
        if (strcmp(name, valve_list[i].name) == 0) {
            return &valve_list[i];
        }
    }
    return NULL;
}

int get_max(valve_t valve_list[MAXVALVES], int valves_n, valve_t *pos1, valve_t *pos2, int time1, int time2) {
    if (time1 <= 1 && time2 <= 1) return 0;

    int max = 0;
    for (int i = 0; i < valves_n; i++) {
        if (valid_valve(&valve_list[i])) {
            int cost1 = find_shortest_path(&valve_list[i], pos1, valve_list, valves_n);
            int newtime1 = time1 - cost1 - 1;
            if (newtime1 > 0) {
                valve_t *newpos1 = &valve_list[i];
                newpos1->open = 1;
                int pressure = 0;
                for (int j = 0; j < valves_n; j++) {
                    if (i != j && valid_valve(&valve_list[j])) {
                        int cost2 = find_shortest_path(&valve_list[j], pos2, valve_list, valves_n);
                        int newtime2 = time2 - cost2 - 1;
                        if (newtime2 > 0) {
                            valve_t *newpos2 = &valve_list[j];
                            newpos2->open = 1;
                            pressure = newpos1->f_rate * newtime1 + newpos2->f_rate *newtime2 + 
                                get_max(valve_list, valves_n, newpos1, newpos2, newtime1, newtime2);
                            newpos2->open = 0;
                            if (pressure > max) {
                                max = pressure;
                            }
                        }
                    }
                }
                if (pressure == 0) {
                    pressure = newpos1->f_rate * newtime1 + get_max(valve_list, valves_n, newpos1, pos2, newtime1, time2);
                    if (pressure > max) {
                        max = pressure;
                    }
                }
                newpos1->open = 0;
            }
        }
    }
    return max;
}

int find_shortest_path (valve_t *dest, valve_t *pos, valve_t valve_list[MAXVALVES], int valves_n) {
    int seen[MAXVALVES];
    for (int i = 0; i < valves_n; i++) {
        if (pos == &valve_list[i]) {
            seen[i] = 1;
        }
        else seen[i] = 0;
    }
    for (int dist = 1; dist < MAXVALVES; dist++) {
        for (int i = 0; i < valves_n; i++) {
            if (seen[i] == dist) {
                for (int j = 0; valve_list[i].next[j].ptr != NULL; j++) {
                    if (valve_list[i].next[j].ptr == dest) {
                        return dist;
                    }
                    int n = valve_list[i].next[j].ptr - valve_list;
                    if (seen[n] == 0) seen[n] = dist + 1;
                }
            }
        }
    }
    return 0;
}

int valid_valve(valve_t *valve) {
    if (valve->open == 0 && valve->f_rate != 0) return 1;
    return 0;
}