#include <algorithm>
#include <optional>
#include <vector>

class MatrixSearch {
	const std::vector<std::vector<int>>& matrice;

   public:
	MatrixSearch(const std::vector<std::vector<int>>& matrix) : matrice(matrix) {}

	std::optional<std::pair<int, int>> query(const int x) const {
		const int n = matrice.size();
		if (n == 0) {
			return std::nullopt;
		}

		for (size_t i = 0; i < n; i++) {
			const auto it = lower_bound(matrice[i].begin(), matrice[i].end(), x);
			if (it != matrice[i].end() && *it == x) {
				const int j = distance(matrice[i].begin(), it);
				return std::optional<std::pair<int, int>>({i, j});
			}
		}
		return std::nullopt;
	}

	std::optional<std::pair<int, int>> query_fast(const int x) const {
		const int n = matrice.size();
		if (n == 0) {
			return std::nullopt;
		}

		int i = 0, j = n - 1;
		while (i < n && j >= 0) {
			if (matrice[i][j] == x) {
				return std::optional<std::pair<int, int>>({i, j});
			} else if (matrice[i][j] > x) {
				j--;
			} else {
				i++;
			}
		}

		return std::nullopt;
	}
};

int main() {}
