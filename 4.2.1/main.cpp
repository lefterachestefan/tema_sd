#include <algorithm>
#include <iostream>
#include <vector>

class MinHeap {
	std::vector<int> heap;

	void heapifyUp(int i) {
		while (i > 0 && heap[(i - 1) / 2] > heap[i]) {
			std::swap(heap[i], heap[(i - 1) / 2]);
			i = (i - 1) / 2;
		}
	}

	void heapifyDown(int i) {
		int smallest = i;
		int left = 2 * i + 1;
		int right = 2 * i + 2;

		if (left < heap.size() && heap[left] < heap[smallest]) {
			smallest = left;
		}
		if (right < heap.size() && heap[right] < heap[smallest]) {
			smallest = right;
		}

		if (smallest != i) {
			std::swap(heap[i], heap[smallest]);
			heapifyDown(smallest);
		}
	}

   public:
	void insert(int x) {
		heap.push_back(x);
		heapifyUp(heap.size() - 1);
	}

	int top() { return heap.empty() ? -1 : heap[0]; }

	void pop() {
		if (heap.empty()) {
			return;
		}
		heap[0] = heap.back();
		heap.pop_back();
		if (!heap.empty()) {
			heapifyDown(0);
		}
	}

	bool empty() { return heap.empty(); }
};

int main() {
	MinHeap h;
	h.insert(10);
	h.insert(5);
	h.insert(15);
	h.insert(3);

	std::cout << h.top() << '\n';
	h.pop();
	std::cout << h.top() << '\n';
}
