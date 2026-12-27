#include <iostream>

using namespace std;

struct Node {
	int value;
	Node* left;
	Node* right;

	explicit Node(int val) : value(val), left(nullptr), right(nullptr) {}
};

void insertNode(Node*& root, int value, int& height) {
	if (root == nullptr) {
		root = new Node(value);
		height = 1;
		return;
	}

	Node* current = root;
	int depth = 1;
	while (true) {
		++depth;
		if (value < current->value) {
			if (current->left == nullptr) {
				current->left = new Node(value);
				break;
			}
			current = current->left;
		} else {
			if (current->right == nullptr) {
				current->right = new Node(value);
				break;
			}
			current = current->right;
		}
	}

	if (depth > height) {
		height = depth;
	}
}

void inorder(Node* root, bool& first) {
	if (root == nullptr) {
		return;
	}

	inorder(root->left, first);
	if (!first) {
		cout << ' ';
	}
	cout << root->value;
	first = false;
	inorder(root->right, first);
}

void destroyTree(Node* root) {
	if (root == nullptr) {
		return;
	}
	destroyTree(root->left);
	destroyTree(root->right);
	delete root;
}

int main() {
	int n;
	if (!(cin >> n)) {
		return 0;
	}

	Node* root = nullptr;
	int height = 0;
	for (int i = 0; i < n; ++i) {
		int value;
		cin >> value;
		insertNode(root, value, height);
	}

	cout << height << '\n';
	bool first = true;
	inorder(root, first);
	cout << '\n';

	destroyTree(root);
	return 0;
}
