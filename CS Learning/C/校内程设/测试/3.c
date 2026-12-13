#include <stdio.h>

int Fin(char a[], int n, char b[]) {
	int i, start, j;
	i = 0;
	while (a[i] != '\0') {
		while (a[i] == ' ') {
			++i;
		}
		if (a[i] == '\0') {
			break;
		}
		start = i;
		while (a[i] != '\0' && a[i] != ' ') {
			++i;
		}
		if (--n == 0) {
			for (j = 0; start + j < i; ++j) {
				b[j] = a[start + j];
			}
			b[j] = '\0';
			return start + 1;
		}
	}
	b[0] = '\0';
	return 0;
}

void Cap(char m[]) {
	int i, j;
	const char lower[] = "abcdefghijklmnopqrstuvwxyz";
	const char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	for (i = 0; m[i] != '\0'; ++i) {
		for (j = 0; lower[j] != '\0'; ++j) {
			if (m[i] == lower[j]) {
				m[i] = upper[j];
				break;
			}
		}
	}
}

void Rep(char a[], int loc, char b[]) {
	int i;

	for (i = 0; b[i] != '\0'; ++i) {
		a[loc - 1 + i] = b[i];
	}
}

int main() {
	char a[202], b[21];
	int i, n, loc;
	if (fgets(a, sizeof a, stdin) == NULL || scanf("%d", &n) != 1) {
		return 0;
	}
	for (i = 0; a[i] != '\0' && a[i] != '\n'; ++i) {
	}
	a[i] = '\0';
	loc = Fin(a, n, b);
	if (loc != 0) {
		Cap(b);
		Rep(a, loc, b);
	}
	puts(a);
	return 0;
}
