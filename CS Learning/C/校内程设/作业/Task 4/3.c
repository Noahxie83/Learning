#include <stdio.h>

int main(){
    int n,ret=0,i,j=1;
    scanf("%d",&n);
    for (i=0;i<n;i++){
        ret+=j;
        j*=2;
    }
    printf("%d\n%d",n*100000,ret);
    return 0;
}