#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int id;
	char name[11];
	int math;
	int english;
	int chinese;
	int total;
} Student;

static int compare_students(const void *a, const void *b)
{
	const Student *first = (const Student *)a;
	const Student *second = (const Student *)b;

	if (first->total != second->total)
		return first->total - second->total;
	if (first->id < second->id)
		return -1;
	if (first->id > second->id)
		return 1;
	return 0;
}

int main(void)
{
	int n;
	Student students[9];

	if (scanf("%d", &n) != 1)
		return 0;
	if (n < 1 || n >= 10) {
		printf("Please input 1-9.\n");
		return 0;
	}

	for (int i = 0; i < n; ++i) {
		if (scanf("%d %10s %d %d %d", &students[i].id, students[i].name,
				  &students[i].math, &students[i].english,
				  &students[i].chinese) != 5)
			return 0;
		students[i].total = students[i].math + students[i].english + students[i].chinese;
	}

	qsort(students, (size_t)n, sizeof(students[0]), compare_students);

	for (int i = 0; i < n; ) {
        int end = i;

        while (end + 1 < n &&
               students[end + 1].total == students[i].total) {
            ++end;
        }

        int rank = n - end;
        for (int j = i; j <= end; ++j) {
            printf("%4d%10d%10s%5d%5d%5d\n", rank, students[j].id,
                   students[j].name, students[j].math, students[j].english,
                   students[j].chinese);
        }

        i = end + 1;
    }

	return 0;
}
