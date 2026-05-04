#include <algorithm>
#include <optional>
#include <vector>

class TwoSum {
	const std::vector<int>& arr;

   public:
	TwoSum(const std::vector<int>& arr) : arr(arr) {}

	std::optional<std::pair<int, int>> query(const int s) const {
		const size_t n = arr.size();
		for (size_t i = 0; i < n - 1; ++i) {
			const int target = s - arr[i];
			const auto it = lower_bound(arr.begin() + i + 1, arr.end(), target);
			if (it != arr.end() && *it == target) {
				const int j = distance(arr.begin(), it);
				return std::optional<std::pair<int, int>>({i, j});
			}
		}
		return std::nullopt;
	}

	std::optional<std::pair<int, int>> query_fast(const int s) const {
		size_t left = 0, right = arr.size() - 1u;
		while (left < right) {
			const long long current_sum = (long long)arr[left] + arr[right];
			if (current_sum == s) {
				return std::optional<std::pair<int, int>>({left, right});
			} else if (current_sum < s) {
				left++;
			} else {
				right--;
			}
		}
		return std::nullopt;
	}
};

int main() {}
