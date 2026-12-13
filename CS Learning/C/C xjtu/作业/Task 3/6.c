#include <stdio.h>

int leap(int year){
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) return 1;
    else return 0;
}
int main(){
    int year, month, day, ret, i, days[12]={31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    ret = 0;
    scanf("%d %d %d", &year, &month, &day);
    if (leap(year) == 1) days[1]=29;
    for (i = 0;i<month - 1;i++){ret+=days[i];}
    ret+=day;
    printf("%d", ret);
    return 0;
}