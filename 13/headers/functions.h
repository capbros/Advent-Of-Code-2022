#include <stdio.h>
#include <stdlib.h>
#include "data.h"


//Function list

//- core functions
int check_pair(char[], char[]);
int compare(node_t *, node_t *);

//- list functions
node_t *get_nodes(char **);
node_t *init_list();
void convert_to_list(int, node_t *);
void swap_lists(node_t **, node_t **);
void print_list(node_t *);
void del_list(node_t **);

//- support functions
int str_to_int(char **);
int is_digit(char);


//Core functions
int check_pair(char line1[], char line2[]) {
    node_t *l1;
    node_t *l2;

    char *c1 = &line1[1];
    char *c2 = &line2[1];

    l1 = get_nodes(&c1);
    l2 = get_nodes(&c2);
    
    print_list(l1);
    printf("\n");
    print_list(l2);
    printf("\n");

    int res = compare(l1, l2);
    del_list(&l1);
    del_list(&l2);
    if (res == -1)
        printf("Something went wrong when comparing this pair\n");
    return res;
}

int compare(node_t *l1, node_t *l2) {
    while (l1 != NULL && l2 != NULL) {
        if (l1->n == -1 || l2->n == -1) {
            node_t *change = NULL;
            if (l1->n != -1) {
                convert_to_list(l1->n, l1);
                change = l1;
            }
            else if (l2->n != -1) {
                convert_to_list(l2->n, l2);
                change = l2;
            }
            int res = compare(l1->child, l2->child);
            if (change != NULL) {
                change->n = change->child->n;
                del_list(&(change->child));
            }
            if (res >= 0) return res;
        }
        else {
            if (l1->n < l2->n) return 1;
            if (l1->n > l2->n) return 0;
        }
        l1 = l1->next;
        l2 = l2->next;
    }
    if (l1 == NULL && l2 == NULL)
        return -1;
    else if (l1 == NULL) 
        return 1;
    else 
        return 0;
}

//List functions
node_t *get_nodes(char **cursor) {
    node_t *head = NULL;
    node_t **last = &head;

    while (**cursor != ']') {
        *last = init_list();
        if (*last == NULL) {
            printf("Couldn't allocate more data on the heap\n");
            return NULL;
        }

        if (is_digit(**cursor)) {
            (*last)->n = str_to_int(cursor);
        }
        else {
            (*cursor)++;
            (*last)->child = get_nodes(cursor);
            (*cursor)++;
        }

        if (**cursor == ',') (*cursor)++;
        last = &((*last)->next);
    }

    return head;
}

node_t *init_list(void) {
    node_t *list = NULL;
    list = (node_t *) malloc(sizeof(node_t));
    if (list != NULL) {
        list->next = NULL;
        list->child = NULL;
        list->n = -1;
    }
    return list;
}

void convert_to_list(int n, node_t *list) {
    list->child = init_list();
    list->child->n = list->n;
    list->n = -1;
}

void swap_lists(node_t **l1, node_t **l2) {
    node_t *temp;
    temp = *l1;
    *l1 = *l2;
    *l2 = temp;
}

void print_list(node_t *l) {
    printf("[");
    if (l == NULL) {
        printf("]");
        return;
    }

    while (l->next != NULL) {
        if (l->n != -1) 
            printf("%d", l->n);
        else {
            print_list(l->child);
        }
        printf(",");
        l = l->next;
    }
    if (l->n != -1) 
        printf("%d", l->n);
    else {
        print_list(l->child);
    }    
    printf("]");    
}

void del_list(node_t **list) {
    node_t *temp;
    while (*list != NULL) {
        if ((*list)->child != NULL) {
            del_list(&((*list)->child));
        }
        temp = *list;
        *list = temp->next;
        free(temp);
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