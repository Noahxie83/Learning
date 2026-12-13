#include <stdio.h>

int main(){
    int a[10][10];
    int rowMin[10];
    int colMin[10];
    int n, m;
    int i, j;
    scanf("%d%d", &n, &m);
    for (i = 0; i < n; ++i) {
        for (j = 0; j < m; ++j) {
            scanf("%d", &a[i][j]);
        }
    }
    for (i = 0; i < n; ++i) {
        rowMin[i] = a[i][0];
        for (j = 1; j < m; ++j) {
            if (a[i][j] < rowMin[i]) {
                rowMin[i] = a[i][j];
            }
        }
    }
    for (j = 0; j < m; ++j) {
        colMin[j] = a[0][j];
        for (i = 1; i < n; ++i) {
            if (a[i][j] < colMin[j]) {
                colMin[j] = a[i][j];
            }
        }
    }
    for (i = 0; i < n; ++i) {
        for (j = 0; j < m; ++j) {
            if (a[i][j] == rowMin[i] && a[i][j] == colMin[j]) {
                printf("%d %d %d\n", a[i][j], i + 1, j + 1);
            }
        }
    }
    return 0;
}
