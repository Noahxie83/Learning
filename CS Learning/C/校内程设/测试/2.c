#include <stdio.h>
#include <limits.h>

#define ROWS 3
#define COLS 5

int main(){
	int row_min[ROWS];
	int col_min[COLS];
	int row, col, value;
	int result = INT_MIN;

	for (col = 0; col < COLS; ++col) {
		col_min[col] = INT_MAX;
	}
	for (row = 0; row < ROWS; ++row) {
		row_min[row] = INT_MAX;
		for (col = 0; col < COLS; ++col) {
			if (scanf("%d", &value) != 1) {
				return 1;
			}
			if (value < row_min[row]) {
				row_min[row] = value;
			}
			if (value < col_min[col]) {
				col_min[col] = value;
			}
		}
		if (row_min[row] > result) {
			result = row_min[row];
		}
	}
	for (col = 0; col < COLS; ++col) {
		if (col_min[col] > result) {
			result = col_min[col];
		}
	}
	printf("%d\n", result);
	return 0;
}
