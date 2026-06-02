#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int n;
	cin >> n;

	if (n <= 1) {
		if (n == 1) {
			int x;
			cin >> x;
		}
		cout << '0';
		return 0;
	}

	priority_queue<long long, vector<long long>, greater<long long>> pq;
	for (int i = 0; i < n; i++) {
		long long x;
		cin >> x;
		pq.push(x);
	}

	long long total_cost = 0;
	while (pq.size() > 1) {
		long long a = pq.top();
		pq.pop();
		long long b = pq.top();
		pq.pop();

		long long sum = a + b;
		total_cost += sum;
		pq.push(sum);
	}

	cout << total_cost;
}
