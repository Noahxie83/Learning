#include <stdio.h>
#include <string.h>
int main(void){
    char str[1000];
    char sub[1000];
    char *p;
    int length;
    if (fgets(str, sizeof(str), stdin) == NULL) {
        return 0;
    }
    if (fgets(sub, sizeof(sub), stdin) == NULL) {
        return 0;
    }
    length = (int)strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
    length = (int)strlen(sub);
    if (length > 0 && sub[length - 1] == '\n') {
        sub[length - 1] = '\0';
    }
    if (sub[0] != '\0') {
        p = strstr(str, sub);
        while (p != NULL) {
            memmove(p, p + strlen(sub), strlen(p + strlen(sub)) + 1);
            p = strstr(p, sub);
        }
    }
    printf("%s\n", str);
    return 0;
}
