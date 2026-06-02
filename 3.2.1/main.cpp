#include <algorithm>
#include <set>
#include <unordered_map>
#include <vector>

class Solution {
   public:
	std::vector<std::vector<int>> threeSum(std::vector<int>& nums) {
		int n = nums.size();
		std::unordered_map<int, std::vector<std::pair<int, int>>> pair_sums;
		for (int i = 0; i < n; ++i) {
			for (int j = i + 1; j < n; ++j) {
				pair_sums[nums[i] + nums[j]].push_back({i, j});
			}
		}

		std::set<std::vector<int>> unique_triplets;
		for (int k = 0; k < n; ++k) {
			int target = -nums[k];
			if (pair_sums.count(target)) {
				for (auto& pair : pair_sums[target]) {
					if (pair.first != k && pair.second != k) {
						std::vector<int> triplet = {nums[pair.first], nums[pair.second], nums[k]};
						std::sort(triplet.begin(), triplet.end());
						unique_triplets.insert(triplet);
					}
				}
			}
		}

		return std::vector<std::vector<int>>(unique_triplets.begin(), unique_triplets.end());
	}
};
