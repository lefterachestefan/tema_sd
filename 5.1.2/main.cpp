#include <algorithm>
#include <fstream>
#include <iostream>
#include <stack>
#include <vector>
using namespace std;

ifstream fin("strabunica.in");
ofstream fout("strabunica.out");

int main() {
	int n;
	fin >> n;
	vector<long long> a(n + 1);

	for (int i = 1; i <= n; i++) {
		fin >> a[i];
	}
	vector<int> stanga(n + 1), dreapta(n + 1);
	stack<int> s;

	for (int i = 1; i <= n; i++) {
		while (!s.empty() && a[s.top()] >= a[i]) {
			s.pop();
		}
		stanga[i] = (s.empty()) ? 0 : s.top();
		s.push(i);
	}

	while (!s.empty()) {
		s.pop();
	}

	for (int i = n; i >= 1; i--) {
		while (!s.empty() && a[s.top()] >= a[i]) {
			s.pop();
		}
		dreapta[i] = (s.empty()) ? (n + 1) : s.top();
		s.push(i);
	}

	long long cost_maxim = 0;
	for (int i = 1; i <= n; i++) {
		long long lungime = dreapta[i] - stanga[i] - 1;
		long long cost_curent = a[i] * lungime;
		cost_maxim = max(cost_maxim, cost_curent);
	}

	fout << cost_maxim << '\n';
}
