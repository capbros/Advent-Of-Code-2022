#include <stdio.h>
#include <stdlib.h>

//TIPI
typedef struct node {
    char crate;
    struct node *next;
} node_t;

typedef node_t *list_t;

//PROTOTIPI
void init_stacks(char row[], list_t stacks[], FILE *input);
void addlast(list_t *L, char el);
list_t newel(char el);
void processop(char row[], int op[]);
int stoint(char row[], int *i);
void movecrates(char row[], list_t stacks[]);
void addfirst(list_t *L, char el);
void delfirst(list_t *L);
void freelist(list_t stacks[]);
list_t gotoel (list_t L, int n);


//MAIN
void main() {
    list_t stacks[9];
    FILE *input;
    char row[100];
    int i;

    for (i = 0; i < 9; i++) stacks[i] = NULL;

    input = fopen("input.txt", "r");

    if (input == NULL) printf("Errore di apertura\n");
    else {
        init_stacks(row, stacks, input);
        while (fgets(row, 100, input) != NULL) {
            movecrates(row, stacks);
        }
        printf("Crates on top:\n");
        for (i = 0; i < 9; i++) printf("%c", stacks[i]->crate);
        printf("\n");
        freelist(stacks);
    }
}



//FUNZIONI
void init_stacks(char row[], list_t stacks[], FILE *input) {
    int i = 0, n;
    while (fgets(row, 100, input) != NULL && row[0] != '\n') {
        i = 0;
        while (row[i] != '\0') {
            if (row[i] >= 'A' && row[i] <= 'Z') {
                n = (i - 1) / 4;
                addlast(&stacks[n], row[i]);
            }
            i++;
        }
    }
}

void addlast(list_t *L, char el) {
    list_t tmp;
    if (*L == NULL) *L = newel(el);
    else {
        tmp = *L;
        while (tmp->next != NULL) {
            tmp = tmp->next;
        }
        tmp->next = newel(el);
    }
}

list_t newel(char el) {
    list_t p_el;
    p_el = (list_t) malloc (sizeof(node_t));
    if (p_el != NULL) {
        p_el->crate = el;
        p_el->next = NULL;
    }
    return p_el;
}

void processop(char row[], int op[]) {
    int i = 0, n = 0;
    while (row[i] != '\0') {
        if (row[i] >= '0' && row[i] <= '9') {
            op[n] = stoint(row, &i);
            n++;
        }
        else i++;
    }
}

int stoint(char row[], int *i) {
    int res = 0;
    while (row[*i] >= '0' && row[*i] <= '9') {
        res = res*10 + (row[*i] - '0');
        (*i)++;
    }
    return res;
}

void movecrates(char row[], list_t stacks[]) {
    int op[3];
    int i;
    list_t source;
    processop(row, op);
    for (i = 0; i < op[0]; i++) {
        source = gotoel(stacks[op[1] - 1], op[0] - i);
        addfirst(&stacks[op[2] - 1], source->crate);
    }
    for (i = 0; i < op[0]; i++) delfirst(&stacks[op[1] - 1]);
}

void addfirst(list_t *L, char el) {
    list_t tmp;

    tmp = newel(el);
    if (tmp != NULL) {
        tmp->next = *L;
        *L = tmp;
    }
}

void delfirst(list_t *L) {
    list_t tmp;
    if (*L != NULL) {
        tmp = (*L)->next;
        free(*L);
        *L = tmp;
    }
}

void freelist(list_t stacks[]) {
    int i;
    for (i = 0; i < 9; i++) {
        while (stacks[i] != NULL) {
            delfirst(&stacks[i]);
        }
    }
}

list_t gotoel (list_t L, int n) {
    int i;
    for (i = 0; i < (n - 1); i++) L = L->next;
    return L;
}