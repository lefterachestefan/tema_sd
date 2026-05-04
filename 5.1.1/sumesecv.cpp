#include <iostream>
#include <vector>

class SumaSecv {
	std::vector<long long> P;

   public:
	SumaSecv(const std::vector<int>& date) {
		auto n = date.size();
		P.assign(n + 1, 0);
		for (size_t i = 0; i < n; i++) {
			P[i + 1] = P[i] + date[i];
		}
	}

	long long query(size_t l, size_t r) const { return P[r + 1] - P[l]; }
};

int main() {
	const std::vector<int> date = {3, 1, 4, 1, 5, 9, 2};
	const SumaSecv ps(date);
	std::cout << ps.query(2, 5) << '\n';
}
