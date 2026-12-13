#include <stdio.h>

int main(){
    int C;
    double F;
    scanf("%d", &C);
    F = C*9/5.0 + 32;
    printf("%.1f\n", F);
    return 0;
}