#include <algorithm>
#include <fstream>
#include <iostream>
#include <stack>
#include <vector>
using namespace std;

ifstream fin("fadema.in");
ofstream fout("fadema.out");

static inline int arie_maxima(const vector<int>& H, int m) {
	stack<int> s;
	vector<int> stanga(m), dreapta(m);

	for (int i = 0; i < m; i++) {
		while (!s.empty() && H[s.top()] >= H[i]) {
			s.pop();
		}
		stanga[i] = s.empty() ? 0 : s.top() + 1;
		s.push(i);
	}

	while (!s.empty()) {
		s.pop();
	}

	for (int i = m - 1; i >= 0; i--) {
		while (!s.empty() && H[s.top()] >= H[i]) {
			s.pop();
		}
		dreapta[i] = s.empty() ? m - 1 : s.top() - 1;
		s.push(i);
	}

	int max_area = 0;
	for (int i = 0; i < m; ++i) {
		int l = dreapta[i] - stanga[i] + 1;
		max_area = max(max_area, H[i] * l);
	}
	return max_area;
}

int main() {
	int n, m;
	fin >> n >> m;
	vector<vector<int>> mat(n, vector<int>(m));

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			fin >> mat[i][j];
		}
	}

	vector<int> H(m, 0);
	int raspuns_global = 1;

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (i == 0) {
				H[j] = 1;
			} else {
				if (mat[i][j] != mat[i - 1][j]) {
					H[j] += 1;
				} else {
					H[j] = 1;
				}
			}
		}

		int start = 0;
		for (int j = 1; j <= m; j++) {
			if (j == m || mat[i][j] == mat[i][j - 1]) {
				vector<int> sub_hist;
				for (int k = start; k < j; k++) {
					sub_hist.push_back(H[k]);
				}

				raspuns_global = max(raspuns_global, arie_maxima(sub_hist, sub_hist.size()));
				start = j;
			}
		}
	}

	fout << raspuns_global << '\n';
}
