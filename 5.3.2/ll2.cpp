#include <iostream>

struct ListNode {
	int data;
	ListNode* next;
	ListNode(int val) : data(val), next(nullptr) {}
};

struct CycleResult {
	bool has_cycle;
	ListNode* start_node;
	size_t length;
};

struct CycleDetector {
	CycleResult query(ListNode* head) const {
		if (!head || !head->next) {
			return {false, nullptr, 0};
		}

		ListNode* slow = head;
		ListNode* fast = head;
		bool cycle_found = false;

		while (fast && fast->next) {
			slow = slow->next;
			fast = fast->next->next;

			if (slow == fast) {
				cycle_found = true;
				break;
			}
		}

		if (!cycle_found) {
			return {false, nullptr, 0};
		}

		slow = head;
		while (slow != fast) {
			slow = slow->next;
			fast = fast->next;
		}

		ListNode* start_node = slow;

		size_t length = 1;
		fast = fast->next;
		while (slow != fast) {
			fast = fast->next;
			length++;
		}

		return {true, start_node, length};
	}
};

int main() {
	ListNode* head = new ListNode(1);
	head->next = new ListNode(2);
	head->next->next = new ListNode(3);
	head->next->next->next = new ListNode(4);
	head->next->next->next->next = new ListNode(5);

	head->next->next->next->next->next = head->next->next;

	CycleDetector detector;
	CycleResult result = detector.query(head);

	if (result.has_cycle) {
		std::cout << "start node value: " << result.start_node->data << "\n";
		std::cout << "cycle length: " << result.length << "\n";
	} else {
		std::cout << "No cycle detected.\n";
	}

	return 0;
}
