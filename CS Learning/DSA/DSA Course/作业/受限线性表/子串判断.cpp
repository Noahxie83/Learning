#include <iostream>
#include <string>

int main() {
	std::string s, t;
	std::getline(std::cin, s);
	std::getline(std::cin, t);

	const std::size_t position = s.find(t);
	if (position == std::string::npos) {
		std::cout << -1;
	} else {
		std::cout << position;
	}

	return 0;
}
