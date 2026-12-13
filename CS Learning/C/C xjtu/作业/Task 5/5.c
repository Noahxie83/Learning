#include <stdio.h>

int main(void){
    int a[11] = {1, 4, 6, 9, 13, 16, 19, 28, 40, 100};
    int x, i;
    scanf("%d", &x);
    i = 9;
    while (i >= 0 && a[i] > x) {
        a[i + 1] = a[i];
        --i;
    }
    a[i + 1] = x;
    for (i = 0; i < 11; ++i) {
        if (i > 0) printf(" ");
        printf("%d", a[i]);
    }
    printf("\n");
    return 0;
}
