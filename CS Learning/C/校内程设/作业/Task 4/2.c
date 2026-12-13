#include <stdio.h>

int is_prime(int n){
    int i;
    if (n%2==0) return 0;
    else {
        for (i=3;i*i<=n;i+=2){
            if (n%i==0) return 0;
        }
    }
    return 1;
}
int main(){
    int n,i,first;
    scanf("%d",&n);
    first=1;
    for (i=11;i<=n;i+=10){
        if (is_prime(i)){
            if (!first) printf(" ");
            printf("%d",i);
            first=0;
        }
    }
    if (first) printf("-1");
    return 0;
}