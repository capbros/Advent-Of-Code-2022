#define ROWS 50
#define COLUMNS 200
#define INF 50*200

//(x, y) point type
typedef struct {
    int x;
    int y;
} point_t;

//Type: (Distance from start, previous node)
typedef struct {
    int dist;
    point_t prev;
} path_t;

//Algorithm table type
typedef struct {
    path_t matrix[ROWS][COLUMNS];
    point_t max;
} table_t;

//Map type
typedef struct {
    char matrix[ROWS][COLUMNS];
    point_t max;
} map_t;

//Tree type (MST)
typedef struct {
    int matrix[ROWS][COLUMNS];
    point_t max;
} tree_t;