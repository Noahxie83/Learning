#include <stdio.h>
#include <string.h>

int main(void){
    char sentence[52];
    int length, i, isPalindrome;
    if (fgets(sentence, sizeof(sentence), stdin) == NULL) {return 0;}
    length = (int)strlen(sentence);
    if (length > 0 && sentence[length - 1] == '\n') {
        sentence[length - 1] = '\0';
        --length;
    }
    isPalindrome = 1;
    for (i = 0; i < length / 2; ++i) {
        if (sentence[i] != sentence[length - 1 - i]) {
            isPalindrome = 0;
            break;
        }
    }
    if (isPalindrome) {printf("Yes\n");} 
    else {printf("No\n");}
    return 0;
}