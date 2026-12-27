#include <iostream>
#include <queue>
#include <vector>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int n;
	if (!(std::cin >> n)) {
		return 0;
	}

	std::vector<std::vector<int>> adjacency(n, std::vector<int>(n));
	for (auto& row : adjacency) {
		for (int& adjacent : row) {
			std::cin >> adjacent;
		}
	}

	std::vector<bool> visited(n, false);
	std::queue<int> pending;
	int components = 0;

	for (int start = 0; start < n; ++start) {
		if (visited[start]) {
			continue;
		}

		++components;
		visited[start] = true;
		pending.push(start);

		while (!pending.empty()) {
			int vertex = pending.front();
			pending.pop();

			for (int next = 0; next < n; ++next) {
				if (adjacency[vertex][next] == 1 && !visited[next]) {
					visited[next] = true;
					pending.push(next);
				}
			}
		}
	}

	std::cout << components << '\n';
	return 0;
}
