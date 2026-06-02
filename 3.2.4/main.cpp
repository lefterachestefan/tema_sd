#include <iostream>
using namespace std;

long long R[100005], P[100005], I[100005], n, q, l, r, x, k;

int main() {
	// mapam fiecare intreg la un nr random
	// o secventa e permutare daca si numai daca xor-ul sumei e egal
	// cu xor-ul numerelor mapate
	for (cin >> n >> q; k <= n + 1; k++) {
		R[k] = k * 0x9E3779B97F4A7C15ULL ^ k;
	}

	// evident precomputare O(n)
	for (k = 1; k <= n && cin >> x; k++) {
		P[k] = P[k - 1] ^ (x < n ? R[x] : R[n + 1]);
		I[k] = I[k - 1] ^ R[k - 1];
	}

	while (q--) {
		cin >> l >> r;
		cout << ((P[r + 1] ^ P[l]) == I[r - l + 1] ? "DA\n" : "NU\n");
	}
}
