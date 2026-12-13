#include <stdio.h>

#define MAX_LENGTH 10

static unsigned int distance(int a, int b) {
	if (a >= b) {
		return (unsigned int)a - (unsigned int)b;
	}
	return (unsigned int)b - (unsigned int)a;
}

void findElement(int *nums1, int len1, int *nums2, int len2, int *result) {
	int i, j;
	unsigned int best_distance, current_distance;
	if (len2 <= 0) {
		return;
	}
	for (i = 0; i < len1; ++i) {
		result[i] = nums2[0];
		best_distance = distance(nums1[i], nums2[0]);
		for (j = 1; j < len2; ++j) {
			current_distance = distance(nums1[i], nums2[j]);
			if (current_distance <= best_distance) {
				best_distance = current_distance;
				result[i] = nums2[j];
			}
		}
	}
}

int main() {
	int nums1[MAX_LENGTH], nums2[MAX_LENGTH], result[MAX_LENGTH];
	int len1, len2, i;
	if (scanf("%d", &len1) != 1 || len1 < 0 || len1 > MAX_LENGTH) {
		return 1;
	}
	for (i = 0; i < len1; ++i) {
		if (scanf("%d", &nums1[i]) != 1) {
			return 1;
		}
	}
	if (scanf("%d", &len2) != 1 || len2 < 1 || len2 > MAX_LENGTH) {
		return 1;
	}
	for (i = 0; i < len2; ++i) {
		if (scanf("%d", &nums2[i]) != 1) {
			return 1;
		}
	}
	findElement(nums1, len1, nums2, len2, result);
	for (i = 0; i < len1; ++i) {
		if (i > 0) {
			putchar(' ');
		}
		printf("%d", result[i]);
	}
	putchar('\n');
	return 0;
}
