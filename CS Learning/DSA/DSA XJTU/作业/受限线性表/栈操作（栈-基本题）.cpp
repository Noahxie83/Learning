#include <iostream>

int main() {
	int stack[100];
	int size = 0;
	int operation;

	while (std::cin >> operation && operation != -1) {
		if (operation == 1) {
			int value;
			std::cin >> value;
			if (size == 100) {
				std::cout << "error ";
			} else {
				stack[size++] = value;
			}
		} else if (operation == 0) {
			if (size == 0) {
				std::cout << "error ";
			} else {
				std::cout << stack[--size] << ' ';
			}
		}
	}

	return 0;
}