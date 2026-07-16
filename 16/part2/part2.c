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
    int user;
    struct {
        char name[NAMELEN + 1];
        struct valve *ptr;
    } next[MAXNEXT];
} valve_t;

//Function declarations
FILE *open_input();
void error(char *type);
valve_t *find_valve(char name[NAMELEN + 1], valve_t valve_list[MAXVALVES], int valves_n);
int get_max(valve_t *set[], int cost[][MAXVALVES], int set_size, int user, int pos, int time);
int find_shortest_path (valve_t *dest, valve_t *pos, valve_t valve_list[MAXVALVES], int valves_n);
int get_max_double(valve_t *set[], int cost[][MAXVALVES], int set_size, int i);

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
    valve_t *start;
    start = find_valve(START, valve_list, valves_n);
    if (start == NULL) {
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

    //Creating a list of just the useful nodes
    valve_t *set[MAXVALVES];
    set[0] = start;
    int set_size = 1;
    for (int i = 0; i < valves_n; i++) {
        if (valve_list[i].f_rate != 0) {
            set[set_size] = &valve_list[i];
            set_size++;
        }
    }

    //Finding the distance among all valves in the useful set
    int cost[MAXVALVES][MAXVALVES];
    for (int i = 0; i < set_size; i++) {
        for (int j = 0; j < set_size; j++) {
            cost[i][j] = find_shortest_path(set[j], set[i], valve_list, valves_n);
        }
    }

    //Finding the maximum amount of pressure that can be released
    set[0]->user = 0;
    set[1]->user = 1;
    int max_pressure = get_max_double(set, cost, set_size, 2);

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

int get_max(valve_t *set[], int cost[][MAXVALVES], int set_size, int user, int pos, int time) {
    if (time <= 1) return 0;

    int max = 0;
    for (int i = 0; i < set_size; i++) {
        if (set[i]->user == user && set[i]->open == 0) {
            int new_time = time - cost[pos][i] - 1;
            if (new_time > 0) {
                set[i]->open = 1;
                int p = set[i]->f_rate * new_time;
                p += get_max(set, cost, set_size, user, i, new_time);
                if (p > max) max = p;
                set[i]->open = 0;
            }
        }
    }
    return max;
}

int find_shortest_path (valve_t *dest, valve_t *pos, valve_t valve_list[MAXVALVES], int valves_n) {
    valve_t *queue[MAXVALVES];
    int visited[MAXVALVES];
    int q_size, q_start, q_end;

    for (int i = 0; i < valves_n; i++) {
        visited[i] = 0;
    }
    visited[pos - valve_list] = 1;

    queue[0] = pos;
    q_size = 1;
    q_start = 0;
    q_end = 1;

    for (int dist = 0; q_size > 0; dist++) {
        int n = q_size;
        for (int i = 0; i < n; i++) {
            valve_t *curr = queue[q_start];
            if (curr == dest) return dist;
            q_start++;
            if (q_start == MAXVALVES) q_start = 0;
            q_size--;
            for (int j = 0; curr->next[j].ptr != NULL; j++) {
                int index = curr->next[j].ptr - valve_list;
                if (visited[index] == 0) {
                    visited[index] = 1;
                    queue[q_end] = curr->next[j].ptr;
                    q_end++;
                    if (q_end == MAXVALVES) q_end = 0;
                    q_size++;
                }
            }
        }
    }
    return -1;
}

int get_max_double(valve_t *set[], int cost[][MAXVALVES], int set_size, int i) {
    int max = 0;
    int p = 0;
    int user;
    if (i < set_size) {
        for (user = 1; user <= 2; user++) {
            set[i]->user = user;
            p = get_max_double(set, cost, set_size, i+1);
            if (p > max) max = p;
        }
        return max;
    }
    for (user = 1; user <= 2; user++) {
        p += get_max(set, cost, set_size, user, 0, TIME);
    }
    return p;

}