#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
	int n;
	if (!(cin >> n)) {
		return 0;
	}

	priority_queue<long long, vector<long long>, greater<long long>> weights;
	for (int i = 0; i < n; ++i) {
		long long weight;
		cin >> weight;
		weights.push(weight);
	}

	long long weightedPathLength = 0;
	while (weights.size() > 1) {
		long long first = weights.top();
		weights.pop();
		long long second = weights.top();
		weights.pop();

		long long combined = first + second;
		weightedPathLength += combined;
		weights.push(combined);
	}

	cout << weightedPathLength;
	return 0;
}
