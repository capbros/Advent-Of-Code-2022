#include <stdio.h>
#include <string.h>

#define WIDTH 700
#define HEIGHT 200
#define LEN 300
#define MAX 30

typedef struct {int x; int y;} point_t;



//FUNCTION DECLARATIONS

//- cave functions
void init_cave(char cave[WIDTH][HEIGHT]);
void update_cave(char cave[WIDTH][HEIGHT], point_t path[MAX]);
void print_cave(char cave[WIDTH][HEIGHT], point_t min, point_t max);
void add_floor(char cave[WIDTH][HEIGHT], int level);

//- path functions
void init_path(point_t path[MAX]);
void new_path(point_t path[MAX], char line[LEN]);
point_t get_min(point_t path[MAX]);
point_t get_max(point_t path[MAX]);

//- sand functions
int move_sand(char cave[WIDTH][HEIGHT], point_t *pos);
int get_total(char cave[WIDTH][HEIGHT], point_t min, point_t max);
int get_total2(char cave[WIDTH][HEIGHT]);

//- support functions
int str_to_int(char **pos);
int is_digit(char c);
int sign_of(int n);
void optimize_edges(point_t *min, point_t *max);



//FUNCTION DEFINITIONS

//Cave functions

void init_cave(char cave[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            cave[x][y] = '.';
        }
    }
}

void update_cave(char cave[WIDTH][HEIGHT], point_t path[MAX]) {
    cave[path[0].x][path[0].y] = '#';
    for (int i = 1; path[i].x != -1; i++) {
        point_t cur = path[i];
        point_t prev = path[i-1];
        int dx = sign_of(cur.x - prev.x);
        int dy = sign_of(cur.y - prev.y);
        cave[cur.x][cur.y] = '#';
        for (int x = prev.x + dx, y = prev.y + dy; x != cur.x || y != cur.y; x += dx, y += dy) {
            cave[x][y] = '#';
        }
    }
}

void print_cave(char cave[WIDTH][HEIGHT], point_t min, point_t max) {
    for (int y = min.y; y <= max.y; y++) {
        for (int x = min.x; x <= max.x; x++) {
            putchar(cave[x][y]);
        }
        printf("\n");
    }
    printf("\n");
}

void add_floor(char cave[WIDTH][HEIGHT], int level) {
    for (int x = 0; x < WIDTH; x++) {
        cave[x][level] = '#';
    }
}


//Path functions

void init_path(point_t path[MAX]) {
    for (int i = 0; i < MAX; i++) {
        path[i].x = -1;
        path[i].y = -1;
    }
}

void new_path(point_t path[MAX], char line[LEN]) {
    char *cursor = line;
    for (int i = 0; ; i++) {
        path[i].x = str_to_int(&cursor);
        cursor++;
        path[i].y = str_to_int(&cursor);
        if (*cursor == ' ')
            cursor += 4;
        else break;
    }
}

point_t get_min(point_t path[MAX]) {
    point_t min = {
        .x = path[0].x,
        .y = path[0].y,
    };
    for (int i = 1; path[i].x != -1; i++) {
        if (path[i].x < min.x) min.x = path[i].x;
        if (path[i].y < min.y) min.y = path[i].y;
    }
    return min;
}

point_t get_max(point_t path[MAX]) {
    point_t max = {
        .x = path[0].x,
        .y = path[0].y,
    };
    for (int i = 1; path[i].x != -1; i++) {
        if (path[i].x > max.x) max.x = path[i].x;
        if (path[i].y > max.y) max.y = path[i].y;
    }
    return max;
}


//Sand functions

int move_sand(char cave[WIDTH][HEIGHT], point_t *pos) {
    if (cave[pos->x][pos->y + 1] == '.') {
        pos->y++;
        return 1;
    }
    if (cave[pos->x - 1][pos->y + 1] == '.') {
        pos->x--;
        pos->y++;
        return 1;
    }
    if (cave[pos->x + 1][pos->y + 1] == '.') {
        pos->x++;
        pos->y++;
        return 1;
    }
    return 0;
}

int get_total(char cave[WIDTH][HEIGHT], point_t min, point_t max) {
    for (int n = 0; ; n++) {
        point_t pos = {
            .x = 500,
            .y = 0,
        };
        while (move_sand(cave, &pos)) {
            if (pos.x < min.x || pos.x > max.x || pos.y >= max.y) return n;
        }
        cave[pos.x][pos.y] = 'o';
    }
}

int get_total2(char cave[WIDTH][HEIGHT]) {
    for (int n = 0; ; n++) {
        point_t pos = {
            .x = 500,
            .y = 0,
        };
        while (move_sand(cave, &pos));
        cave[pos.x][pos.y] = 'o';
        if (pos.x == 500 && pos.y == 0) 
            return n + 1;
    }
}


//Support functions

int str_to_int(char **pos) {
    int n = 0;
    while (is_digit(**pos)) {
        n = n * 10 + (**pos - '0');
        (*pos)++;
    }
    return n;
}

int is_digit(char c) {
    if (c >= '0' && c <= '9')
        return 1;
    return 0;
}

int sign_of(int n) {
    if (n > 0) return 1;
    else if (n < 0) return -1;
    else return 0;
}

void optimize_edges(point_t *min, point_t *max) {
    max->y += 2;
    max->x = 500 + max->y;
    min->x = 500 - max->y;
}