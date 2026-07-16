int strtoint(char s[]) {
    int i, res = 0;
    for (i = 0; s[i] >= '0' && s[i] <= '9'; i++) {
        res = res*10 + (s[i] - '0');
    }
    return res;
}