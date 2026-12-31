#include <iostream>
#include <sstream>
#include <string>

struct Node {
	int value;
	Node* next;

	explicit Node(int value) : value(value), next(nullptr) {}
};

void append(Node*& head, Node*& tail, int value) {
	Node* node = new Node(value);
	if (head == nullptr) {
		head = tail = node;
	} else {
		tail->next = node;
		tail = node;
	}
}

Node* readList(const std::string& line) {
	Node* head = nullptr;
	Node* tail = nullptr;
	std::istringstream input(line);
	int value;

	while (input >> value) {
		append(head, tail, value);
	}
	return head;
}

Node* unionLists(const Node* first, const Node* second) {
	Node* result = nullptr;
	Node* tail = nullptr;

	while (first != nullptr || second != nullptr) {
		int value;
		if (second == nullptr ||
			(first != nullptr && first->value < second->value)) {
			value = first->value;
			first = first->next;
		} else if (first == nullptr || second->value < first->value) {
			value = second->value;
			second = second->next;
		} else {
			value = first->value;
			first = first->next;
			second = second->next;
		}

		if (tail == nullptr || tail->value != value) {
			append(result, tail, value);
		}
	}
	return result;
}

void deleteList(Node* head) {
	while (head != nullptr) {
		Node* next = head->next;
		delete head;
		head = next;
	}
}

int main() {
	std::string firstLine;
	std::string secondLine;
	std::getline(std::cin, firstLine);
	std::getline(std::cin, secondLine);

	Node* first = readList(firstLine);
	Node* second = readList(secondLine);
	Node* result = unionLists(first, second);

	bool isFirst = true;
	for (const Node* current = result; current != nullptr; current = current->next) {
		if (!isFirst) {
			std::cout << ' ';
		}
		std::cout << current->value;
		isFirst = false;
	}
	std::cout << '\n';

	deleteList(first);
	deleteList(second);
	deleteList(result);
	return 0;
}
