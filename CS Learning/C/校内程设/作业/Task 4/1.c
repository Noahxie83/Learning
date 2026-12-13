#include <stdio.h>

int main(){
    int n,i,a=1,b=2,tmp;
    double ret=0;
    scanf("%d",&n);
    for (i=0;i<n;i++){
        ret+=b/(double)a;
        tmp=b,b+=a,a=tmp;
    }
    printf("%.2f",ret);
    return 0;
}