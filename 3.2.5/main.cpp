// fun fact: problema asta mi-a amintit de superpermutari si cum nu
// avem un algoritm eficient pt a le gasi
// https://en.wikipedia.org/wiki/Superpermutation

#include <algorithm>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

ifstream fin("subsecvente2.in");
ofstream fout("subsecvente2.out");

typedef unsigned long long ull;

bool check(const int len, const vector<string>& s) {
	if (len == 0) {
		return true;
	}
	vector<ull> common;

	for (int k = 0; k < s.size(); ++k) {
		if (s[k].size() < len) {
			return false;
		}
		vector<ull> current;
		ull mask = (1ULL << len) - 1, h = 0;

		for (int i = 0; i < s[k].size(); ++i) {
			h = ((h << 1) | (s[k][i] - 'a')) & ((1ULL << len) - 1);
			if (i >= len - 1) {
				current.push_back(h);
			}
		}
		sort(current.begin(), current.end());
		current.erase(unique(current.begin(), current.end()), current.end());

		if (k == 0) {
			common = std::move(current);
		} else {
			vector<ull> next_common;
			set_intersection(common.begin(), common.end(), current.begin(), current.end(),
							 back_inserter(next_common));
			common = std::move(next_common);
		}
		if (common.empty()) {
			return false;
		}
	}
	return true;
}

int main() {
	int n;
	fin >> n;
	vector<string> s(n);
	for (int i = 0; i < n; ++i) {
		fin >> s[i];
	}

	int low = 0, high = 60, ans = 0;
	while (low <= high) {
		int mid = (low + high) / 2;
		if (check(mid, s)) {
			ans = mid, low = mid + 1;
		} else {
			high = mid - 1;
		}
	}
	fout << ans;
}
