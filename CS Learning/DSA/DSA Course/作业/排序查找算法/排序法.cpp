#include <algorithm>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::string line;
	std::getline(std::cin, line);
	std::istringstream input(line);
	std::vector<int> numbers;
	int value;
	while (input >> value) {
		numbers.push_back(value);
	}

	std::size_t k;
	if (!(std::cin >> k) || k > numbers.size()) {
		return 0;
	}

	std::partial_sort(numbers.begin(), numbers.begin() + k, numbers.end());

	for (std::size_t i = 0; i < k; ++i) {
		if (i > 0) {
			std::cout << ' ';
		}
		std::cout << numbers[i];
	}
	std::cout << '\n';
	return 0;
}
