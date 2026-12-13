#include <stdio.h>

int main(){
    int n, m;
    scanf("%d", &n);
    m = 0;
    if (n<100 || n>=1000){m = -1;}
    else {m+=n/100+(n%100)/10*10+(n%10)*100;}
    printf("%d\n", m);
    return 0;
}