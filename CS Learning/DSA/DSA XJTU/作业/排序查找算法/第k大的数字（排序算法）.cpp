#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int n, k;
	if (!(std::cin >> n >> k) || k < 1 || k > n) {
		return 0;
	}

	std::priority_queue<long long, std::vector<long long>, std::greater<long long>> largest;

	for (int i = 0; i < n; ++i) {
		long long value;
		if (!(std::cin >> value)) {
			return 0;
		}

		if (i < k) {
			largest.push(value);
		} else if (value > largest.top()) {
			largest.pop();
			largest.push(value);
		}
	}

	std::cout << largest.top() << '\n';
	return 0;
}
