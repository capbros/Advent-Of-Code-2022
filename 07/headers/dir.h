#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "conversion.h"
#define MAX 30
#define maxcont 10
#define maxname 20
#define maxsum 100000
#define diskspace 70000000
#define systemspace 30000000 

typedef struct e {
    struct {
        char name[maxname];
        int size;
    } file[maxcont];
    
    struct {
        char name[maxname];
        struct e *adr;
    } childdir[maxcont];

    struct e *prev;
} dir_t;

typedef dir_t *list_t;

//FUNZIONI
list_t mkmaindir();
void mkdir(list_t currdir, char row[]);
void mkfile(list_t currdir, char row[]);
list_t cd(list_t currdir, char name[]);
void ls(char row[], FILE * input, list_t currdir);
list_t dobashop(char row[], list_t currdir, FILE *input);
int getsum(list_t currdir);
int getsumtot(list_t currdir);

list_t mkmaindir() {
    list_t newdir;
    int i;
    
    newdir = (list_t) malloc (sizeof(dir_t));
    if (newdir != NULL) {
        newdir->prev = NULL;
        for (i = 0; i < maxcont; i++) {
            strcpy ((newdir->file)[i].name, "\n");
            (newdir->file)[i].size = -1;

            (newdir->childdir)[i].adr = NULL;
            strcpy((newdir->childdir)[i].name, "\n");
        }
    }
    return newdir;
}

void mkdir(list_t currdir, char row[]) {
    list_t newdir;
    int i;
    char *name;

    name = row + 4;

    for (i = 0; i < maxcont && (currdir->childdir)[i].adr != NULL; i++)
        if (!strcmp(name, (currdir->childdir)[i].name)) return;

    newdir = (list_t) malloc (sizeof(dir_t));
    if (newdir != NULL) {
        //initialization
        newdir->prev = currdir;
        for (i = 0; i < maxcont; i++) {
            strcpy ((newdir->file)[i].name, "\n");
            (newdir->file)[i].size = -1;

            (newdir->childdir)[i].adr = NULL;
            strcpy((newdir->childdir)[i].name, "\n");
        }
        for (i = 0; i < maxcont; i++) {
            if ((currdir->childdir)[i].adr == NULL) {
                (currdir->childdir)[i].adr = newdir;
                strcpy((currdir->childdir)[i].name, name);
                return;
            }
        }
    }
}

void mkfile(list_t currdir, char row[]) {
    int i;
    char *name;

    for (i = 0; row[i] >= '0' && row[i] <= '9'; i++);
    name = &(row[i + 1]);
    for (i = 0; i < maxcont && (currdir->file)[i].size != -1; i++)
        if ( !strcmp((currdir->file)[i].name, name) ) return;

    for (i = 0; i < maxcont; i++) {
        if ((currdir->file)[i].size == -1) {
            (currdir->file)[i].size = strtoint(row);
            strcpy((currdir->file)[i].name, name);
            return;
        }
    }
}

list_t cd(list_t currdir, char row[]) {
    list_t newdir;
    int i;
    char *name;

    name = &(row[5]);

    if (!strcmp(name, "..\n")) {
        if (currdir->prev != NULL)
            newdir = currdir->prev;
        else newdir = currdir;
        return newdir;
    }
    else {
        for (i = 0; i < maxcont; i++) {
            if (!strcmp(name, (currdir->childdir)[i].name)) {
                newdir = (currdir->childdir)[i].adr;
                return newdir;
            }
        }
    }
    return currdir;
}

void ls(char row[], FILE * input, list_t currdir) {
    int i = 0;
    while (fgets(row, MAX, input) != NULL && row[0] != '$') {
        if (row[0] >= '0' && row[0] <= '9') mkfile(currdir, row);
        else mkdir(currdir, row);
    }
}

list_t dobashop(char row[], list_t currdir, FILE *input) {
    if (row[2] == 'c') {
        currdir = cd(currdir, row);
        fgets(row, MAX, input);
    }
    else ls(row, input, currdir);
    return currdir;
}

int getsum (list_t currdir) {
    int i, sum = 0;
    for (i = 0; i < maxcont && (currdir->file)[i].size != -1; i++) {
        sum += (currdir->file)[i].size;
    }
    for (i = 0; i < maxcont && (currdir->childdir)[i].adr != NULL; i++) {
        sum += getsum((currdir->childdir)[i].adr);
    }
    return sum;
}

int getsumtot (list_t currdir) {
    int currsum, sum = 0;
    int i;

    currsum = getsum(currdir);
    if (currsum <= maxsum) sum += currsum;
    for (i = 0; i < maxcont && (currdir->childdir)[i].adr != NULL; i++) {
        sum += getsumtot((currdir->childdir)[i].adr);
    }
    return sum;
}

int getdelsum (list_t currdir, int spaceneed, int deldir) {
    int currsum, i;

    currsum = getsum(currdir);
    if (currsum >= spaceneed && currsum < deldir) deldir = currsum;

    for (i = 0; i < maxcont && (currdir->childdir)[i].adr != NULL; i++) {
        deldir = getdelsum((currdir->childdir)[i].adr, spaceneed, deldir);
    }
    return deldir;
}