#include <stdio.h>

#define FRUIT_COUNT 6

struct fruitinfo {
	int id;
	char name[21];
	float quantity;
	float price;
};

void set(struct fruitinfo *t)
{
	scanf("%d %20s %f %f", &t->id, t->name, &t->quantity, &t->price);
}

void print(struct fruitinfo *t)
{
	printf("%d %s %.2f %.2f\n", t->id, t->name, t->quantity, t->price);
}

void sortfruit(struct fruitinfo *t)
{
	int i, j;
	for (i = 1; i < FRUIT_COUNT; ++i) {
		struct fruitinfo current = t[i];
		float current_sales = current.quantity * current.price;
		j = i;
		while (j > 0 && t[j - 1].quantity * t[j - 1].price > current_sales) {
			t[j] = t[j - 1];
			--j;
		}
		t[j] = current;
	}
}

int main(void)
{
	struct fruitinfo fruits[FRUIT_COUNT];
	int i;

	for (i = 0; i < FRUIT_COUNT; ++i)
		set(&fruits[i]);

	sortfruit(fruits);

	for (i = 0; i < FRUIT_COUNT; ++i)
		print(&fruits[i]);

	return 0;
}
