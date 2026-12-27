#include <iostream>
#include <queue>
#include <stack>

int main() {
	int n;
	if (!(std::cin >> n)) {
		return 0;
	}

	std::queue<int> Q;
	std::stack<int> S;

	for (int i = 0; i < n; ++i) {
		int value;
		std::cin >> value;
		Q.push(value);
	}

	while (!Q.empty()) {
		S.push(Q.front());
		Q.pop();
	}
	while (!S.empty()) {
		Q.push(S.top());
		S.pop();
	}

	for (int i = 0; i < n; ++i) {
		if (i > 0) {
			std::cout << ' ';
		}
		std::cout << Q.front();
		Q.pop();
	}
	std::cout << '\n';
	return 0;
}
