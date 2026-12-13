#include <stdio.h>
#include <string.h>

int main(void){
    char str[1000];
    char temp;
    int length;
    int i, j;
    if (fgets(str, sizeof(str), stdin) == NULL) {return 0;}
    length = (int)strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
        --length;
    }
    for (i = 0; i < length - 1; ++i) {
        for (j = 0; j < length - 1 - i; ++j) {
            if (str[j] > str[j + 1]) {
                temp = str[j];
                str[j] = str[j + 1];
                str[j + 1] = temp;
            }
        }
    }
    for (i = 0; i < length; ++i) {
        if (i == 0 || str[i] != str[i - 1]) {putchar(str[i]);}
    }
    putchar('\n');
    return 0;
}
