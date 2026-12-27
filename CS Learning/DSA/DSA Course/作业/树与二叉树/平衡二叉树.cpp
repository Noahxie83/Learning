#include <cstdlib>
#include <algorithm>
#include <iostream>
#include <memory>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct TreeNode {
	int value;
	TreeNode* left = nullptr;
	TreeNode* right = nullptr;

	explicit TreeNode(int v) : value(v) {}
};

int heightIfBalanced(TreeNode* node) {
	if (node == nullptr) {
		return 0;
	}

	int leftHeight = heightIfBalanced(node->left);
	if (leftHeight == -1) {
		return -1;
	}

	int rightHeight = heightIfBalanced(node->right);
	if (rightHeight == -1 || abs(leftHeight - rightHeight) > 1) {
		return -1;
	}

	return max(leftHeight, rightHeight) + 1;
}

int main() {
	vector<string> tokens;
	string token;
	while (cin >> token) {
		tokens.push_back(token);
	}

	vector<unique_ptr<TreeNode>> nodes;
	TreeNode* root = nullptr;
	queue<TreeNode*> parents;
	size_t index = 0;

	if (!tokens.empty() && tokens[0] != "None") {
		nodes.push_back(unique_ptr<TreeNode>(new TreeNode(stoi(tokens[0]))));
		root = nodes.back().get();
		parents.push(root);
		index = 1;
	}

	while (!parents.empty() && index < tokens.size()) {
		TreeNode* parent = parents.front();
		parents.pop();

		if (index < tokens.size() && tokens[index] != "None") {
			nodes.push_back(unique_ptr<TreeNode>(new TreeNode(stoi(tokens[index]))));
			parent->left = nodes.back().get();
			parents.push(parent->left);
		}
		++index;

		if (index < tokens.size() && tokens[index] != "None") {
			nodes.push_back(unique_ptr<TreeNode>(new TreeNode(stoi(tokens[index]))));
			parent->right = nodes.back().get();
			parents.push(parent->right);
		}
		++index;
	}

	cout << (heightIfBalanced(root) != -1 ? "True" : "False") << '\n';
	return 0;
}
