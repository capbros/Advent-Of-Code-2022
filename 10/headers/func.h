#include <math.h>

int checkop(char row[]) {
    if (row[0] == 'a') return 1;
    return 0;
}

int checkadd(char s[]) {
    int i;
    int res = 0;
    if (s[0] == '-') {
        for (i = 1; s[i] >= '0' && s[i] <= '9'; i++)
            res = res*10 + (s[i]-'0');
        return -res;
    }
    for (i = 0; s[i] >= '0' && s[i] <= '9'; i++) 
        res = res*10 + (s[i]-'0');
    return res;
}

void drawpxl(int x, int j, char *crt) {
    if (abs(x-j) <= 1) *crt = '#';
    else *crt = '.';
}