#include <iostream>
#include <queue>
#include <vector>

using namespace std;

class MedianFinder {
   private:
	priority_queue<int> lower;
	priority_queue<int, vector<int>, greater<int>> upper;

   public:
	MedianFinder() {}

	void addNum(int num) {
		lower.push(num);
		upper.push(lower.top());
		lower.pop();

		if (lower.size() < upper.size()) {
			lower.push(upper.top());
			upper.pop();
		}
	}

	double findMedian() {
		if (lower.size() > upper.size()) {
			return lower.top();
		} else {
			return (lower.top() + upper.top()) / 2.0;
		}
	}
};

int main() {}
