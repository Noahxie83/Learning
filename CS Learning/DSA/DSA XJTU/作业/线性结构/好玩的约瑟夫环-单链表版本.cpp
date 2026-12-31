#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>

struct Node {
	int number;
	Node* next;

	explicit Node(int value) : number(value), next(nullptr) {}
};

// Build a circular singly linked list in the initial number order.
void createList(int people, Node*& head, Node*& tail) {
	head = nullptr;
	tail = nullptr;

	for (int number = 1; number <= people; ++number) {
		Node* node = new Node(number);
		if (head == nullptr) {
			head = tail = node;
		} else {
			tail->next = node;
			tail = node;
		}
	}

	if (tail != nullptr) {
		tail->next = head;
	}
}

void playRound(Node*& head, Node*& tail, std::size_t people,
			   std::uint64_t password) {
	Node* resultHead = nullptr;
	Node* resultTail = nullptr;
	Node* previous = tail;
	Node* current = head;
	std::size_t remaining = people;

	while (remaining > 0) {
		const std::size_t steps = static_cast<std::size_t>(
			(password - 1) % static_cast<std::uint64_t>(remaining));
		for (std::size_t i = 0; i < steps; ++i) {
			previous = current;
			current = current->next;
		}

		Node* next = current->next;
		if (remaining == 1) {
			head = nullptr;
			tail = nullptr;
		} else {
			previous->next = next;
			if (current == head) {
				head = next;
			}
			if (current == tail) {
				tail = previous;
			}
		}

		current->next = nullptr;
		if (resultHead == nullptr) {
			resultHead = resultTail = current;
		} else {
			resultTail->next = current;
			resultTail = current;
		}

		--remaining;
		current = next;
	}

	head = resultHead;
	tail = resultTail;
	tail->next = head;
}

void printList(const Node* head, std::size_t people) {
	const Node* current = head;
	for (std::size_t i = 0; i < people; ++i) {
		std::cout << std::setw(4) << current->number;
		current = current->next;
	}
	std::cout << '\n';
}

void destroyList(Node*& head, std::size_t people) {
	Node* current = head;
	for (std::size_t i = 0; i < people; ++i) {
		Node* next = current->next;
		delete current;
		current = next;
	}
	head = nullptr;
}

int main() {
	int people;
	if (!(std::cin >> people) || people <= 0) {
		return 0;
	}

	Node* head;
	Node* tail;
	createList(people, head, tail);

	std::uint64_t password;
	while (std::cin >> password) {
		playRound(head, tail, static_cast<std::size_t>(people), password);
	}

	printList(head, static_cast<std::size_t>(people));
	destroyList(head, static_cast<std::size_t>(people));
	return 0;
}
