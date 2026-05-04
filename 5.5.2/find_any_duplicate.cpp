#include <iostream>
#include <optional>
#include <vector>

std::optional<int> findDuplicate(const std::vector<int>& nums) {
	if (nums.empty()) {
		return std::nullopt;
	}
	int slow = nums[0], fast = nums[nums[0]];
	while (slow != fast) {
		slow = nums[slow];
		fast = nums[nums[fast]];
	}
	slow = nums[0];
	while (slow != fast) {
		slow = nums[slow], fast = nums[fast];
	}
	return std::optional<int>(slow);
}

int main() {
	const std::vector<int> nums = {1, 3, 4, 2, 5, 3};
	const auto duplicate = findDuplicate(nums);
	if (duplicate.has_value()) {
		std::cout << duplicate.value() << '\n';
	} else {
		std::cout << "no dup\n";
	}
}
