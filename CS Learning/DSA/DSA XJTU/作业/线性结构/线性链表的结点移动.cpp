#include <iostream>

using namespace std;

struct node {
	int data;
	node* link;
};

/*
解题思路：
先根据输入建立单链表，再遍历链表，记录最大值结点的前驱结点以及尾结点。
找到最大值结点后，若它不是尾结点，就将它从原位置摘下并接到尾结点之后。
最后从头结点开始依次输出链表中的数据。
*/
int main() {
	node dummy{0, nullptr};
	node* tail = &dummy;

	int value;
	while (cin >> value) {
		tail->link = new node{value, nullptr};
		tail = tail->link;
	}

	// 记录最大值结点的前驱结点，同时找到链表尾结点。
	node* maxPrev = &dummy;
	node* prev = &dummy;
	for (node* current = dummy.link; current != nullptr; current = current->link) {
		if (prev == &dummy || current->data > maxPrev->link->data) {
			maxPrev = prev;
		}
		prev = current;
	}

	// 将最大值结点摘下并接到链表末尾。
	if (maxPrev->link != nullptr && maxPrev->link != tail) {
		node* maxNode = maxPrev->link;
		maxPrev->link = maxNode->link;
		tail->link = maxNode;
		maxNode->link = nullptr;
		tail = maxNode;
	}

	bool first = true;
	for (node* current = dummy.link; current != nullptr; current = current->link) {
		if (!first) {
			cout << ' ';
		}
		cout << current->data;
		first = false;
	}
	cout << '\n';

	node* current = dummy.link;
	while (current != nullptr) {
		node* next = current->link;
		delete current;
		current = next;
	}

	return 0;
}
