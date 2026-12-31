#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main() {
	int nodeCount;
	std::string start;
	if (!(std::cin >> nodeCount >> start)) {
		return 0;
	}
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	std::unordered_map<std::string, std::vector<std::string>> graph;
	for (int i = 0; i < nodeCount; ++i) {
		std::string line;
		std::getline(std::cin, line);

		const auto colon = line.find(':');
		const auto open = line.find('{', colon);
		const auto close = line.find('}', open);
		if (colon == std::string::npos || open == std::string::npos ||
			close == std::string::npos) {
			continue;
		}

		std::istringstream nodeStream(line.substr(0, colon));
		std::string node;
		nodeStream >> node;
		auto& neighbors = graph[node];

		std::istringstream entries(line.substr(open + 1, close - open - 1));
		std::string entry;
		while (std::getline(entries, entry, ',')) {
			std::istringstream neighborStream(entry.substr(0, entry.find(':')));
			std::string neighbor;
			if (neighborStream >> neighbor) {
				neighbors.push_back(neighbor);
			}
		}
	}

	std::queue<std::string> pending;
	std::unordered_set<std::string> visited;
	pending.push(start);
	visited.insert(start);

	bool first = true;
	while (!pending.empty()) {
		const std::string node = pending.front();
		pending.pop();

		if (!first) {
			std::cout << ' ';
		}
		std::cout << node;
		first = false;

		const auto neighbors = graph.find(node);
		if (neighbors == graph.end()) {
			continue;
		}
		for (const auto& neighbor : neighbors->second) {
			if (visited.insert(neighbor).second) {
				pending.push(neighbor);
			}
		}
	}
	std::cout << '\n';
	return 0;
}
