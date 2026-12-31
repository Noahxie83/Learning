#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

int main() {
	std::string firstLine;
	if (!std::getline(std::cin >> std::ws, firstLine)) {
		return 0;
	}

	// 输入没有单独给出顶点数，首行的数字个数就是顶点数。
	std::istringstream firstRow(firstLine);
	std::vector<std::vector<long long>> graph(1);
	long long weight;
	while (firstRow >> weight) {
		graph.front().push_back(weight);
	}

	const int vertexCount = static_cast<int>(graph.front().size());
	if (vertexCount == 0) {
		return 0;
	}

	graph.resize(vertexCount);
	for (int row = 1; row < vertexCount; ++row) {
		graph[row].resize(vertexCount);
		for (long long& edge : graph[row]) {
			if (!(std::cin >> edge)) {
				return 0;
			}
		}
	}

	char startLabel, endLabel;
	if (!(std::cin >> startLabel >> endLabel)) {
		return 0;
	}
	const int start = startLabel - 'A';
	const int end = endLabel - 'A';
	if (start < 0 || start >= vertexCount || end < 0 || end >= vertexCount) {
		return 0;
	}

	const long long maxDistance = std::numeric_limits<long long>::max();
	std::vector<long long> distance(vertexCount, -1);
	std::vector<bool> visited(vertexCount, false);
	distance[start] = 0;

	for (int step = 0; step < vertexCount; ++step) {
		int current = -1;
		for (int vertex = 0; vertex < vertexCount; ++vertex) {
			if (!visited[vertex] && distance[vertex] >= 0 &&
				(current == -1 || distance[vertex] < distance[current])) {
				current = vertex;
			}
		}

		if (current == -1 || current == end) {
			break;
		}

		visited[current] = true;
		for (int next = 0; next < vertexCount; ++next) {
			const long long edge = graph[current][next];
			if (visited[next] || edge < 0 || edge > maxDistance - distance[current]) {
				continue;
			}

			const long long candidate = distance[current] + edge;
			if (distance[next] == -1 || candidate < distance[next]) {
				distance[next] = candidate;
			}
		}
	}

	std::cout << distance[end] << '\n';
	return 0;
}
