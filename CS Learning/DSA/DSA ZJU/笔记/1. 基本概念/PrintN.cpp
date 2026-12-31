#include <bits/stdc++.h>

void PrintN1(int N){
    for (int i=1;i<=N;i++) printf("%d\n",i);
    return ;
}
void PrintN2(int N){
    if (N) {
        PrintN2(N-1);
        printf("%d\n",N);
    }
    return;
}
int main(){
    // PrintN1(100000);
    PrintN2(100000);// 空间复杂度极大不运行
    return 0;
}