#include <iostream>
#include <stack>
using namespace std;

int main() {
	stack<pair<int, int>> s;
	int n;

	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	cin >> n;

	for (int i = 1; i <= n; i++) {
		int x;
		cin >> x;
		while (!s.empty() && s.top().first >= x) {
			s.pop();
		}
		if (s.empty()) {
			cout << "0 ";
		} else {
			cout << s.top().second << ' ';
		}
		s.push({x, i});
	}
}
