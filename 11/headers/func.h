#include <stdio.h>
#include "headers\types.h"

#define MAXROW 150

//LISTA FUNZIONI
    //generiche
    int charnum (char c);
    int charsgn (char c);
    int stoint (char *);
    //specifiche
    void getmnk(FILE *in, mnk_t *mnk_i);
    int domnkact(mnk_t mnk[], int n);
    int mnkop (mnk_t mnk, int obj);
    void mnkthrow(mnk_t mnk[], int cur, int new);


int charnum (char c) {
    if (c >= '0' && c <= '9') return 1;
    return 0;
}

int charsgn (char c) {
    if (c == '+' || c == '*' || c == '-' || c == '/')
        return 1;
    return 0;
}

int stoint (char *pos) {
    int n;
    n = 0;
    while (charnum(*pos)) {
        n = n*10 + (*pos - '0');
        pos++;
    }
    return n;
}

void getmnk (FILE *in, mnk_t *mnk) {
    char row[MAXROW], *curpos;
    int i;

    fgets(row, MAXROW, in);

    //object read;
    fgets(row, MAXROW, in);
    curpos = row;
    while (!charnum(*curpos) && *curpos != '\0')
        curpos++;
    for (i = 0; *curpos != '\0'; i++) {
        mnk->obj[i] = stoint(curpos);
        while (charnum(*curpos)) 
            curpos++;
        while (!charnum(*curpos) && *curpos != '\0')
            curpos++;
    }

    //operation read;
    fgets(row, MAXROW, in);
    curpos = row;
    while (!charsgn(*curpos) && *curpos != '\0') 
        curpos++;
    mnk->op.sgn = *curpos;
    curpos += 2;
    if (*curpos == 'o')
        mnk->op.n = 0;
    else mnk->op.n = stoint(curpos);

    //test read;
    fgets(row, MAXROW, in);
    curpos = row;
    while (!charnum(*curpos) && *curpos != '\0') 
        curpos++;
    mnk->test = stoint(curpos);

    //action read;
    for (i = 0; i < 2; i++) {
        fgets(row, MAXROW, in);
        curpos = row;
        while (!charnum(*curpos) && *curpos != '\0')
            curpos++;
        mnk->action[i] = stoint(curpos);
    }

    fgets(row, MAXROW, in);    
}

int domnkact(mnk_t mnk[], int n) {
    int i;

    for (i = 0; mnk[n].obj[0] != -1 && i < MAXOBJ; i++) {
        mnk[n].obj[0] = mnkop(mnk[n], mnk[n].obj[0]);
        mnk[n].obj[0] /= 3;
        if (mnk[n].obj[0] % mnk[n].test == 0) 
            mnkthrow(mnk, n, mnk[n].action[0]);
        else mnkthrow(mnk, n, mnk[n].action[1]);
    }

    return i;
}

int mnkop (mnk_t mnk, int obj) {
    if (mnk.op.n == 0)
        mnk.op.n = obj;
    
    switch(mnk.op.sgn) {
        case '+': 
            obj += mnk.op.n;
            return obj;
        case '*': 
            obj *= mnk.op.n;
            return obj;
        default: return 0;
    }
}

void mnkthrow(mnk_t mnk[], int cur, int new) {
    int i;
    for (i = 0; mnk[new].obj[i] != -1 && i < MAXOBJ; i++);
    mnk[new].obj[i] = mnk[cur].obj[0];
    for (i = 0; mnk[cur].obj[i] != -1 && i < MAXOBJ - 1; i++) 
        mnk[cur].obj[i] = mnk[cur].obj[i+1];
}