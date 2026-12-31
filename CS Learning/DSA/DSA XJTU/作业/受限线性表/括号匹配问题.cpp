#include <iostream>
#include <string>
#include <vector>

int main() {
	std::string expression;
	if (!std::getline(std::cin, expression)) {
		std::cout << 0;
		return 0;
	}

	std::vector<char> brackets;
	bool matched = true;

	for (std::size_t i = 0; i < expression.size() && matched;) {
		char current = expression[i];

		if (i + 2 < expression.size() &&
			static_cast<unsigned char>(expression[i]) == 0xEF &&
			static_cast<unsigned char>(expression[i + 1]) == 0xBC &&
			(static_cast<unsigned char>(expression[i + 2]) == 0x88 ||
			 static_cast<unsigned char>(expression[i + 2]) == 0x89)) {
			current = static_cast<unsigned char>(expression[i + 2]) == 0x88 ? '(' : ')';
			i += 3;
		} else {
			++i;
		}

		if (current == '(' || current == '[' || current == '{') {
			brackets.push_back(current);
		} else if (current == ')' || current == ']' || current == '}') {
			if (brackets.empty()) {
				matched = false;
			} else {
				char opening = brackets.back();
				brackets.pop_back();
				if ((current == ')' && opening != '(') ||
					(current == ']' && opening != '[') ||
					(current == '}' && opening != '{')) {
					matched = false;
				}
			}
		}
	}

	if (!brackets.empty()) {
		matched = false;
	}

	std::cout << (matched ? 1 : 0);
	return 0;
}
