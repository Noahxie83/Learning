#include <bits/stdc++.h>
#define MAXN 10
#define MAXK 1e7
using namespace std;
double f1(int n, double a[], double x){
    double p=a[0];
    for (int i=1;i<=n;i++) p+=(a[i]*pow(x,i));
    return p;
}

double f2(int n, double a[], double x){
    double p=a[n];
    for (int i=n;i>0;i--) p=a[i-1]+x*p;
    return p;
}

clock_t start, stop;
double duration;
int main(){
    double a[MAXN];
    for (int i=0;i<MAXN;i++) a[i]=(double)i;
    start=clock();// start 存 main 函数从开始运行，一直到 start 被赋值时刻走过的 ticks
    for (int i=0;i<MAXK;i++) f1(MAXN-1,a,1.1);
    stop=clock();// stop 存 main 函数从开始运行，一直到 stop 被赋值时刻走过的 ticks
    duration=((double)(stop-start))/CLK_TCK;
    cout << "ticks1=" << (double)(stop-start) <<"\n";
    cout << "duration1=" << scientific << setprecision(2) << duration <<"\n";
    
    start=clock();
    for (int i=0;i<MAXK;i++) f2(MAXN-1,a,1.1);
    stop=clock();
    duration=((double)(stop-start))/CLK_TCK;
    cout << "ticks1=" << (double)(stop-start) <<"\n";
    cout << "duration2=" << scientific << setprecision(2) << duration <<"\n";
    /* f1比f2差了一个数量级 */
}