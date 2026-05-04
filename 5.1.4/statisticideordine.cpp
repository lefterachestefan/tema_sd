#include <cstdlib>
#include <vector>

class KthSmallest {
   public:
	int partition(std::vector<int>& a, const int left, const int right) {
		int pivotIndex = left + rand() % (right - left + 1);
		std::swap(a[pivotIndex], a[right]);

		int pivotValue = a[right];
		int i = left;

		for (int j = left; j < right; ++j) {
			if (a[j] <= pivotValue) {
				std::swap(a[i], a[j]);
				i++;
			}
		}

		std::swap(a[i], a[right]);
		return i;
	}

	int query(std::vector<int>& a, const int k) {
		const int n = a.size();
		if (k < 1 || k > n) {
			return -1;
		}

		int left = 0;
		int right = n - 1;
		int targetIndex = k - 1;

		while (left <= right) {
			const int p = partition(a, left, right);

			if (p == targetIndex) {
				return a[p];
			} else if (p > targetIndex) {
				right = p - 1;
			} else {
				left = p + 1;
			}
		}
		return -1;
	}
};

int main() {}
