#include <string>
#include <vector>
using namespace std;

class Solution {
   public:
	string removeDuplicates(string s, int k) {
		vector<pair<char, int>> stk;
		for (const char& c : s) {
			if (!stk.empty() && stk.back().first == c) {
				stk.back().second++;
				if (stk.back().second == k) {
					stk.pop_back();
				}
			} else {
				stk.push_back({c, 1});
			}
		}
		string result;
		for (auto& [c, i] : stk) {
			result.append(i, c);
		}
		return result;
	}
};
