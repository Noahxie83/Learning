#include <stdio.h>

int isprime(int n);

int main(){
    int n;
    scanf("%d", &n);
    printf("%d\n", isprime(n));
    return 0;
}
int isprime(int n){
    int i;
    if (n < 2) {
        return 0;
    }
    for (i = 2; i <= n / i; ++i) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}