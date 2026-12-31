#include <cctype>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

bool isNullNode(string value) {
	for (char& ch : value) {
		ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
	}
	return value == "none" || value == "null" || value == "#";
}

int main() {
	string input, line;
	while (getline(cin, line)) {
		input += line;
		input += ' ';
	}

	// Also accept common array notation such as [3, 9, 20, None].
	for (char& ch : input) {
		if (ch == '[' || ch == ']' || ch == ',') {
			ch = ' ';
		}
	}

	istringstream stream(input);
	vector<string> nodes;
	string value;
	while (stream >> value) {
		nodes.push_back(value);
	}

	if (nodes.empty() || isNullNode(nodes[0])) {
		cout << 0 << '\n';
		return 0;
	}

	queue<int> pending;
	pending.push(1);  // Store each queued node's depth.
	size_t next = 1;
	int maximumDepth = 1;

	while (!pending.empty() && next < nodes.size()) {
		int depth = pending.front();
		pending.pop();

		for (int child = 0; child < 2 && next < nodes.size(); ++child, ++next) {
			if (!isNullNode(nodes[next])) {
				int childDepth = depth + 1;
				pending.push(childDepth);
				maximumDepth = max(maximumDepth, childDepth);
			}
		}
	}

	cout << maximumDepth << '\n';
	return 0;
}
