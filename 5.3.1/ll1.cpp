#include <iostream>
#include <stdexcept>

using namespace std;

struct Node {
	int data;
	Node* next;
	Node* prev;

	Node(const int val) : data(val), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList {
	Node* head;
	Node* tail;
	size_t size;

   public:
	DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

	~DoublyLinkedList() {
		while (head != nullptr) {
			erase_front();
		}
	}

	void insert_front(const int val) {
		Node* newNode = new Node(val);
		if (head == nullptr) {
			head = tail = newNode;
		} else {
			newNode->next = head;
			head->prev = newNode;
			head = newNode;
		}
		size++;
	}

	void erase_front() {
		if (head == nullptr) {
			return;
		}

		Node* temp = head;
		head = head->next;

		if (head != nullptr) {
			head->prev = nullptr;
		} else {
			tail = nullptr;
		}
		delete temp;
		size--;
	}

	void insert_back(const int val) {
		Node* newNode = new Node(val);
		if (tail == nullptr) {
			head = tail = newNode;
		} else {
			newNode->prev = tail;
			tail->next = newNode;
			tail = newNode;
		}
		size++;
	}

	void erase_back() {
		if (tail == nullptr) {
			return;
		}

		Node* temp = tail;
		tail = tail->prev;

		if (tail != nullptr) {
			tail->next = nullptr;
		} else {
			head = nullptr;
		}
		delete temp;
		size--;
	}

	Node* find_by_value(const int val) const {
		Node* curr = head;
		while (curr != nullptr) {
			if (curr->data == val) {
				return curr;
			}
			curr = curr->next;
		}
		return nullptr;
	}

	Node* find_by_index(const size_t index) const {
		if (index >= size) {
			return nullptr;
		}

		Node* curr = head;
		for (size_t i = 0; i < index; ++i) {
			curr = curr->next;
		}
		return curr;
	}

	void insert_at(const size_t index, const int val) {
		if (index > size) {
			throw out_of_range("Index out of bounds");
		}
		if (index == 0) {
			insert_front(val);
			return;
		}
		if (index == size) {
			insert_back(val);
			return;
		}

		Node* curr = find_by_index(index);
		Node* newNode = new Node(val);

		newNode->prev = curr->prev;
		newNode->next = curr;
		curr->prev->next = newNode;
		curr->prev = newNode;

		size++;
	}

	void erase_at(const size_t index) {
		if (index >= size) {
			throw out_of_range("Index out of bounds");
		}
		if (index == 0) {
			erase_front();
			return;
		}
		if (index == size - 1) {
			erase_back();
			return;
		}

		Node* nodeToErase = find_by_index(index);

		nodeToErase->prev->next = nodeToErase->next;
		nodeToErase->next->prev = nodeToErase->prev;

		delete nodeToErase;
		size--;
	}

	const size_t get_size() const { return size; }

	void print() const {
		Node* curr = head;
		while (curr != nullptr) {
			cout << curr->data << " <-> ";
			curr = curr->next;
		}
		cout << "NULL\n";
	}
};

int main() {
	DoublyLinkedList list;

	list.insert_back(10);
	list.insert_back(20);
	list.insert_front(5);
	list.print();

	list.insert_at(2, 15);
	list.print();

	list.erase_at(1);
	list.print();

	list.erase_back();
	list.print();

	return 0;
}
