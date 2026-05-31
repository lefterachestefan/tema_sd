#include <optional>
#include <stack>
using namespace std;

bool knows(int a, int b);

static inline optional<int> gaseste(int n) {
	stack<int> s;
	for (int i = 0; i < n; i++) {
		s.push(i);
	}

	while (s.size() > 1) {
		// la fiecare iteratie scapam de un candidat deci cred ca avem O(n)?
		int a = s.top();
		s.pop();
		int b = s.top();
		s.pop();

		if (knows(a, b)) {
			s.push(b);
		} else {
			s.push(a);
		}
	}

	int candidate = s.top();

	// verificare
	for (int i = 0; i < n; i++) {
		if (i != candidate) {
			if (knows(candidate, i) || !knows(i, candidate)) {
				return {};
			}
		}
	}

	return candidate;
}
