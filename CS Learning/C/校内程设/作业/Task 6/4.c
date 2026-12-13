#include <stdio.h>

int comb(int a, int b);

int main(void){
    int a, b;

    scanf("%d%d", &a, &b);
    printf("%d\n", comb(a, b));

    return 0;
}

int comb(int a, int b){
    return (a % 10) * 1000   /* a 的个位放到千位 */
         + (b % 10) * 100    /* b 的个位放到百位 */
         + (a / 10) * 10     /* a 的十位放到十位 */
         + (b / 10);         /* b 的十位放到个位 */
}