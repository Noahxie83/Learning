#include <stdio.h>

int main(){
    double s, t;
    scanf("%lf", &s);
    switch ((int)(s / 1000)){
        case 0: t = 0;    break;
        case 1: t = 0.10; break;
        case 2: t = 0.15; break;
        case 3: t = 0.20; break;
        default:t = 0.25;
    }
    printf("%.2f\n", s * (1 - t));
    return 0;
}