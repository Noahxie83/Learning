#include <stdio.h>

int main(void) {
    int n;
    int count[20000] = {0};
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        ++count[x + 20000/2];
    }
    int first = 1;
    for (int i = 0; i < 20000; ++i) {
        while (count[i] > 0) {
            if (!first) printf(" ");
            printf("%d", i - 20000/2);
            first = 0;
            --count[i];
        }
    }
    printf("\n");
    return 0;
}
