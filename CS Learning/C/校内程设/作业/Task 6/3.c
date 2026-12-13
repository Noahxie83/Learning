#include <stdio.h>

int loop(int x);
int main(void){
    int a, b, i;
    scanf("%d%d", &a, &b);
    for (i = a; i <= b; ++i) {
        if (i % 2 == 0 && loop(i)) {
            printf("%d\n", i);
        }
    }
    return 0;
}

int loop(int x){
    int high = 1;
    int low;
    if (x < 0) {
        return 0;
    }
    while (x / high >= 10) {
        high *= 10;
    }
    while (high >= 10) {
        low = x % 10;

        if (x / high != low) {
            return 0;
        }
        x = (x % high) / 10;
        high /= 100;
    }
    return 1;
}