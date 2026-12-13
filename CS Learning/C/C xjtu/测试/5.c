#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 20
#define FIELD_SIZE 11

struct Classroom {
	char id[FIELD_SIZE];
	char building[FIELD_SIZE];
	int capacity;
};

void LoadRooms(struct Classroom *rooms, int n) {
	int i;
	for (i = 0; i < n; ++i) {
		scanf("%10s %10s %d", rooms[i].id, rooms[i].building,
			  &rooms[i].capacity);
	}
}

int FindRooms(struct Classroom *rooms, int n, int cap, struct Classroom *result) {
	int i, count = 0;
	for (i = 0; i < n; ++i) {
		if (rooms[i].capacity >= cap) {
			result[count] = rooms[i];
			++count;
		}
	}
	return count;
}

void SortRooms(struct Classroom *rooms, int n){
	int i, j;
	struct Classroom current;
	for (i = 1; i < n; ++i) {
		current = rooms[i];
		j = i;
		while (j > 0 &&
			   (rooms[j - 1].capacity < current.capacity ||
				(rooms[j - 1].capacity == current.capacity &&
				 strcmp(rooms[j - 1].building, current.building) > 0))) {
			rooms[j] = rooms[j - 1];
			--j;
		}
		rooms[j] = current;
	}
}

void PrintRooms(struct Classroom *rooms, int n){
	int i;
	for (i = 0; i < n; ++i) {
		printf("%s %s %d\n", rooms[i].id, rooms[i].building,
			   rooms[i].capacity);
	}
}

int main(){
	struct Classroom rooms[MAX_ROOMS];
	struct Classroom result[MAX_ROOMS];
	int n, cap, count;
	if (scanf("%d %d", &n, &cap) != 2 || n < 0 || n > MAX_ROOMS) {
		return 0;
	}

	LoadRooms(rooms, n);
	count = FindRooms(rooms, n, cap, result);
	if (count == 0) {
		puts("not found");
	} else {
		SortRooms(result, count);
		PrintRooms(result, count);
	}

	return 0;
}
