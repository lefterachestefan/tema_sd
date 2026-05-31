#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

struct Info {
	bool vizitat = false;
	int tata_x, tata_y;
	string operatie;
};

Info viz[1005][1005];

int main() {
	int A, B, C;
	cin >> A >> B >> C;
	queue<pair<int, int>> q;
	q.push({0, 0});
	viz[0][0].vizitat = true;
	int sol_x = -1, sol_y = -1;
	while (!q.empty()) {
		const auto [x, y] = q.front();
		q.pop();

		if (x == C || y == C) {
			sol_x = x;
			sol_y = y;
			break;
		}
		pair<int, int> urmatoarele[6];
		string nume_op[6] = {"R A", "R B", "A C", "B C", "A B", "B A"};
		urmatoarele[0] = {A, y};
		urmatoarele[1] = {x, B};
		urmatoarele[2] = {0, y};
		urmatoarele[3] = {x, 0};
		const int tAB = min(x, B - y);
		urmatoarele[4] = {x - tAB, y + tAB};
		const int tBA = min(y, A - x);
		urmatoarele[5] = {x + tBA, y - tBA};

		// ma intreb care era flag-ul ala pt aggressive loop unrolling?
		for (int i = 0; i < 6; i++) {
			const int nx = urmatoarele[i].first;
			const int ny = urmatoarele[i].second;

			if (!viz[nx][ny].vizitat) {
				viz[nx][ny].vizitat = true;
				viz[nx][ny].tata_x = x;
				viz[nx][ny].tata_y = y;
				viz[nx][ny].operatie = nume_op[i];
				q.push({nx, ny});
			}
		}
	}

	vector<string> istoric_operatii;
	int curr_x = sol_x;
	int curr_y = sol_y;

	while (curr_x != 0 || curr_y != 0) {
		istoric_operatii.push_back(viz[curr_x][curr_y].operatie);
		const int aux_x = viz[curr_x][curr_y].tata_x;
		const int aux_y = viz[curr_x][curr_y].tata_y;
		curr_x = aux_x;
		curr_y = aux_y;
	}

	reverse(istoric_operatii.begin(), istoric_operatii.end());

	cout << istoric_operatii.size() << '\n';
	for (const string& op : istoric_operatii) {
		cout << op << '\n';
	}
}
