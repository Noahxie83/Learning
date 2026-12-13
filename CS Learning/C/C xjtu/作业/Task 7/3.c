#include <stdio.h>

void str_bin(char *str1, char *str2){
	char merged[201];
	int i = 0, j = 0, k = 0;

	while (str1[i] != '\0' && str2[j] != '\0') {
		if (str1[i] < str2[j]) {
			merged[k++] = str1[i++];
		} else if (str1[i] > str2[j]) {
			merged[k++] = str2[j++];
		} else {
			merged[k++] = str1[i++];
			++j;
		}
	}

	while (str1[i] != '\0')
		merged[k++] = str1[i++];
	while (str2[j] != '\0')
		merged[k++] = str2[j++];

	merged[k] = '\0';
	for (i = 0; i <= k; ++i)
		str1[i] = merged[i];
}

int main(){
	char str1[201], str2[101];

	if (scanf("%100s%100s", str1, str2) != 2)
		return 0;

	str_bin(str1, str2);
	printf("%s\n", str1);
	return 0;
}
