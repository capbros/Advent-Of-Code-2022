#define MAXL 220
#define PACKETS 310

typedef struct node {
    int n;
    struct node *next;
    struct node *child;
} node_t;
