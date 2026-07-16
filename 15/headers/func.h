#include <stdio.h>
#include <math.h>

#define LEN 80
#define LINES 35
#define LIMIT 4000000
#define TUNING 4000000


typedef struct {
    int x;
    int y;
} pos_t;


//FUNCTION DECLARATIONS

void get_pos(char line[], pos_t *sens, pos_t *beac);
int dist(pos_t point, pos_t origin);
pos_t get_distress(pos_t sensors[], int ranges[], int n);
int is_covered(pos_t point, pos_t sensors[], int ranges[], int n, int cur);
void print_tuningf(pos_t distress);

int str_to_int(char **);
int is_digit(char);
void push_curs(char **);


//FUNCTION DEFINITIONS

void get_pos(char line[], pos_t *sens, pos_t *beac) {
    char *curs = line;
    push_curs(&curs);
    sens->x = str_to_int(&curs);
    push_curs(&curs);
    sens->y = str_to_int(&curs);
    push_curs(&curs);
    beac->x = str_to_int(&curs);
    push_curs(&curs);
    beac->y = str_to_int(&curs);
}

int dist(pos_t point, pos_t origin) {
    int dist;
    dist = abs(point.y - origin.y) + abs(point.x - origin.x);
    return dist;
}

pos_t get_distress(pos_t sensors[], int ranges[], int n) {
    for (int i = 0; i < n; i++) {
        int d = ranges[i] + 1;
        pos_t c = sensors[i];
        for (int y = c.y - d; y <= c.y + d && y <= LIMIT; y++) {
            if (y >= 0) {
                int rest = d - abs(y - c.y);
                for (int x = c.x - rest; x <= c.x + rest && x <= LIMIT; x += rest * 2) {
                    if (x >= 0) {
                        pos_t current = {
                            .x = x,
                            .y = y,
                        };
                        if (!is_covered(current, sensors, ranges, n, i))
                            return current;
                        if (rest == 0) break;
                    }
                }
            }
        }
    }
    pos_t error = {
        .x = -1,
        .y = -1,
    };
    return error;
}

int is_covered(pos_t point, pos_t sensors[], int ranges[], int n, int cur) {
    for (int i = 0; i < n; i++) {
        if (i != cur && dist(point, sensors[i]) <= ranges[i]) {
            return 1;
        }
    }
    return 0;
}

void print_tuningf(pos_t distress) {
    distress.x *= 4;
    int first = distress.x / 10;
    int rest = (distress.x - first * 10) * 1000000 + distress.y;
    printf("%d%d\n\n", first, rest);
}

int str_to_int(char **curs) {
    int n = 0;
    int sign = 1;
    if (**curs == '-') {
        sign = -1;
        (*curs)++;
    }
    while (is_digit(**curs)) {
        n = n*10 + (**curs - '0');
        (*curs)++;
    }
    return n * sign;
}

int is_digit(char c) {
    if (c >= '0' && c <= '9') return 1;
    return 0;
}

void push_curs(char **curs) {
    while (!is_digit(**curs) && **curs != '-') (*curs)++;
}
