#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int read_array(int a[])
{
    char line[1024];
    char *p;
    char *end;
    int n;

    if (fgets(line, sizeof(line), stdin) == NULL) {return 0;}
    n = 0;
    p = line;
    while (*p != '\0') {
        while (isspace((unsigned char)*p)) {++p;}
        if (*p == '\0') {break;}
        a[n] = (int)strtol(p, &end, 10);
        if (end == p) {break;}
        ++n;
        p = end;
    }
    return n;
}
int main(void){
    int a[20], b[20], result[40];
    int n1, n2, n3;
    int i, j, found, temp;
    n1 = read_array(a);
    n2 = read_array(b);
    n3 = 0;
    for (i = 0; i < n1; ++i) {
        found = 0;
        for (j = 0; j < n2; ++j) {
            if (a[i] == b[j]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            result[n3] = a[i];
            ++n3;
        }
    }
    for (i = 0; i < n2; ++i) {
        found = 0;
        for (j = 0; j < n1; ++j) {
            if (b[i] == a[j]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            result[n3] = b[i];
            ++n3;
        }
    }
    for (i = 0; i < n3 - 1; ++i) {
        for (j = 0; j < n3 - 1 - i; ++j) {
            if (result[j] < result[j + 1]) {
                temp = result[j];
                result[j] = result[j + 1];
                result[j + 1] = temp;
            }
        }
    }
    for (i = 0; i < n3; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", result[i]);
    }
    printf("\n");
    return 0;
}
