#include <iostream>
#include <vector>

int main() {
	int p, m, n;
	if (!(std::cin >> p >> m >> n)) {
		return 0;
	}

	std::vector<long long> table(m, -1);
	std::vector<int> probeCounts(m, 0);

	for (int i = 0; i < n; ++i) {
		long long key;
		std::cin >> key;
		int address = static_cast<int>(key % p);
		int count = 1;

		while (table[address] != -1) {
			address = (address + 1) % m;
			++count;
		}

		table[address] = key;
		probeCounts[address] = count;
	}

	for (int address = 0; address < m; ++address) {
		if (address > 0) {
			std::cout << ' ';
		}
		std::cout << address;
	}
	std::cout << '\n';

	for (int address = 0; address < m; ++address) {
		if (address > 0) {
			std::cout << ' ';
		}
		std::cout << table[address];
	}
	std::cout << '\n';

	for (int address = 0; address < m; ++address) {
		if (address > 0) {
			std::cout << ' ';
		}
		std::cout << probeCounts[address];
	}
	std::cout << '\n';

	return 0;
}
