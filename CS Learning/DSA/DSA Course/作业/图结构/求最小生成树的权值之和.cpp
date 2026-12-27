#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

struct Edge {
	int from;
	int to;
	long long weight;
};

int findRoot(std::vector<int>& parent, int vertex) {
	while (parent[vertex] != vertex) {
		parent[vertex] = parent[parent[vertex]];
		vertex = parent[vertex];
	}
	return vertex;
}

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int n, count;
	if (!(std::cin >> n >> count)) {
		return 0;
	}

	// 下三角中的每个三元组对应一条无向边。
	std::vector<Edge> edges(count);
	for (Edge& edge : edges) {
		std::cin >> edge.from >> edge.to >> edge.weight;
	}

	// Kruskal 算法按权值从小到大处理边。
	std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
		return a.weight < b.weight;
	});

	// 顶点编号为 1 到 n，用并查集维护连通分量。
	std::vector<int> parent(n + 1);
	std::vector<int> size(n + 1, 1);
	std::iota(parent.begin(), parent.end(), 0);

	long long totalWeight = 0;
	int chosen = 0;
	for (const Edge& edge : edges) {
		int rootA = findRoot(parent, edge.from);
		int rootB = findRoot(parent, edge.to);
		if (rootA == rootB) {
			continue;
		}

		// 将较小的分量合并到较大的分量，避免形成过深的树。
		if (size[rootA] < size[rootB]) {
			std::swap(rootA, rootB);
		}
		parent[rootB] = rootA;
		size[rootA] += size[rootB];
		totalWeight += edge.weight;
		if (++chosen == n - 1) {
			break;
		}
	}

	std::cout << totalWeight << '\n';
	return 0;
}
