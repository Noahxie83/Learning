#include <stdio.h>

int main(){
    int x, y, z, sum;
    double mean;
    scanf("%d %d %d", &x, &y, &z);
    sum = x + y + z;
    mean = sum/3.0;
    printf("%d\n%.2f\n", sum, mean);
    return 0; 
}