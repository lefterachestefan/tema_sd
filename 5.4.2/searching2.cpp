#include <cstdint>

const uint64_t sqrt_binary_search(const uint64_t n) {
	if (n == 0 || n == 1) {
		return n;
	}

	uint64_t left = 1, right = n, ans;

	while (left <= right) {
		// poor java
		const uint64_t mid = left + (right - left) / 2;

		if (mid <= n / mid) {
			ans = mid;
			left = mid + 1;
		} else {
			right = mid - 1;
		}
	}
	return ans;
}
