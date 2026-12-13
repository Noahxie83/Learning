#include <stdio.h>

void fun(int *p, int n){
	int i, j;
	for (i = 0; i < n - 1; i++) {
		for (j = 0; j < n - 1 - i; j++) {
			if (p[j] < p[j + 1]) {
				int temp = p[j];
				p[j] = p[j + 1];
				p[j + 1] = temp;
			}
		}
	}
}

int main(void){
	int numbers[5];
	int i;

	for (i = 0; i < 5; i++) {
		if (scanf("%d", &numbers[i]) != 1) {
			return 1;
		}
	}

	fun(numbers, 5);

	for (i = 0; i < 5; i++) {
		if (i > 0) {
			printf(",");
		}
		printf("%d", numbers[i]);
	}
	printf("\n");

	return 0;
}
