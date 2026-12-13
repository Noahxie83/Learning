#include <stdio.h>

void itob(int n, int b, char s[]);

int main(){
    int n, b;
    char s[100];
    scanf("%d%d", &n, &b);
    itob(n, b, s);
    printf("%s\n", s);
    return 0;
}

void itob(int n, int b, char s[]){
    const char digits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    unsigned int u;
    int i, start, left, right;
    char ch;
    if (n < 0) {
        u = (unsigned int)(-(n + 1)) + 1u;
    } else {
        u = (unsigned int)n;
    }
    i = 0;
    if (n < 0) {
        s[i] = '-';
        ++i;
    }
    start = i;
    do {
        s[i] = digits[u % (unsigned int)b];
        ++i;
        u /= (unsigned int)b;
    } while (u != 0);
    s[i] = '\0';
    left = start;
    right = i - 1;
    while (left < right) {
        ch = s[left];
        s[left] = s[right];
        s[right] = ch;
        ++left;
        --right;
    }
}