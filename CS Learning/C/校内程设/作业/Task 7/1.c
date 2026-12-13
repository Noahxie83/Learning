#include <stdio.h>

int sum(int *p, int n){
	int total = 0;
	for (int i = 0; i < n; ++i) {
		total += p[i];
	}
	return total;
}

int main(){
	int numbers[5];
	for (int i = 0; i < 5; ++i) {
		scanf("%d", &numbers[i]);
	}

	printf("%d\n", sum(numbers, 5));
	return 0;
}
