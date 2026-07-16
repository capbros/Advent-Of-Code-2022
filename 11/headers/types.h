#define MAXOBJ 65
#define POSS 2

typedef struct {
    int obj[64];
    struct {
        char sgn;
        int n;
    } op;
    int test;
    int action[POSS];
} mnk_t;