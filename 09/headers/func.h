#include <stdio.h>
#include <stdlib.h>
#include "conversion.h"
#include <math.h>

#define MAX 150

typedef struct{
    int x;
    int y;
} pos_t;

typedef struct e {
    pos_t pos;
    struct e *next;
} node_t;

typedef node_t *ls_t;

pos_t getmove(char row[]);
pos_t move(pos_t move, pos_t posH, pos_t posT, ls_t Tvisited);
int signof(int n);
void add_diffel(ls_t Tvisited, pos_t posH);
ls_t addel(pos_t posH);
void moverope(pos_t move, pos_t rope[], ls_t visited);

pos_t getmove(char row[]) {
    char *num_p;
    int space;
    pos_t move;

    num_p = row + 2;
    space = stoint(num_p);

    switch(row[0]) {
        case 'U': 
            move.x = 0;
            move.y = space;
            break;
        case 'D':
            move.x = 0;
            move.y = -space;
            break;
        case 'R':
            move.x = space;
            move.y = 0;
            break;
        case 'L':
            move.x = -space;
            move.y = 0;
            break;
        default: 
            move.x = 0;
            move.y = 0;
            break;
    }

    return move;
}

pos_t move(pos_t move, pos_t posH, pos_t posT, ls_t Tvisited) {
    int i;
    int dist;

    for (i = 0; i < abs(move.x); i++) {
        posH.x = posH.x + signof(move.x);
        if (abs(posH.x - posT.x) > 1) {
            posT.x = posT.x + signof(posH.x - posT.x);
            posT.y = posT.y + signof(posH.y - posT.y);

            add_diffel(Tvisited, posT);
        }
    }

    for (i = 0; i < abs(move.y); i++) {
        posH.y = posH.y + signof(move.y);
        if (abs(posH.y - posT.y) > 1) {
            posT.x = posT.x + signof(posH.x - posT.x);
            posT.y = posT.y + signof(posH.y - posT.y);

            add_diffel(Tvisited, posT);
        }
    }

    return posT;
}

int signof(int n) {
    if (n > 0) return 1;
    if (n < 0) return -1;
    return 0;
}

void add_diffel(ls_t Tvisited, pos_t posT) {
    ls_t prev = NULL;
    while (Tvisited != NULL) {
        if (Tvisited->pos.x == posT.x && Tvisited->pos.y == posT.y) return;
        prev = Tvisited;
        Tvisited = Tvisited->next;
    }
    prev->next = addel(posT);
}

ls_t addel(pos_t posT) {
    ls_t newel;
    
    newel = (ls_t) malloc(sizeof(node_t));

    if (newel != NULL) {
        newel->next = NULL;
        newel->pos = posT;
    }
    return newel;
}

int sizeofls (ls_t Tvisited) {
    int cont = 0;
    while (Tvisited != NULL) {
        cont++;
        Tvisited = Tvisited->next;
    }
    return cont;
}

void moverope(pos_t move, pos_t rope[], ls_t visited) {
    int i, j;
    int distx, disty;

    for (i = 0; i < abs(move.x); i++) {
        rope[0].x += signof(move.x);
        for (j = 1; j < 10; j++) {
            distx = rope[j-1].x - rope[j].x;
            disty = rope[j-1].y - rope[j].y;
            if (abs(distx) > 1 || abs(disty) > 1){
                rope[j].x += signof(distx);
                rope[j].y += signof(disty);
            }
        }
        add_diffel(visited, rope[9]);
    }

    for (i = 0; i < abs(move.y); i++) {
        rope[0].y += signof(move.y);
        for (j = 1; j < 10; j++) {
            distx = rope[j-1].x - rope[j].x;
            disty = rope[j-1].y - rope[j].y;
            if (abs(distx) > 1 || abs(disty) > 1){
                rope[j].x += signof(distx);
                rope[j].y += signof(disty);
            }
        }
        add_diffel(visited, rope[9]);
    }
}