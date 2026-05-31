#include <fstream>
#include <queue>
#include <vector>
using namespace std;

// clasic lee (am făcut în cls a 9-a)

ifstream fin("alee.in");
ofstream fout("alee.out");
int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

int main() {
	int n, m;
	if (!(fin >> n >> m)) {
		return 0;
	}

	vector<vector<int>> parc(n + 1, vector<int>(n + 1, 0));

	for (int i = 0; i < m; i++) {
		int x, y;
		fin >> x >> y;
		parc[x][y] = -1;  // ocupat
	}

	int x1, y1, x2, y2;
	fin >> x1 >> y1 >> x2 >> y2;

	vector<vector<int>> dist(n + 1, vector<int>(n + 1, 0));
	queue<pair<int, int>> q;

	q.push({x1, y1});
	dist[x1][y1] = 1;

	while (!q.empty()) {
		const auto [x, y] = q.front();
		q.pop();

		if (x == x2 && y == y2) {
			break;
		}

		for (int i = 0; i < 4; i++) {
			const int nx = x + dx[i];
			const int ny = y + dy[i];
			if (nx >= 1 && nx <= n && ny >= 1 && ny <= n) {
				if (parc[nx][ny] != -1 && dist[nx][ny] == 0) {
					dist[nx][ny] = dist[x][y] + 1;
					q.push({nx, ny});
				}
			}
		}
	}

	fout << dist[x2][y2] << "\n";
}
