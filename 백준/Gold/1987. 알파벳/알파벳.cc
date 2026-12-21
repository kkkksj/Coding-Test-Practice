#include <iostream>
#include <string>

#define MAXN 20

using namespace std;

int r, c;
string grid[MAXN + 1];
bool checked[30];
bool visited[MAXN + 1][MAXN + 1];
int maxlen = -1;
int i_list[4] = { -1, 1, 0, 0 };
int j_list[4] = { 0, 0, -1, 1 };

void Search(int i, int j, int len) {
	maxlen = max(maxlen, len);

	for (int d = 0; d < 4; d++) {
		int nexti = i + i_list[d];
		int nextj = j + j_list[d];
		
		if (nexti < 0 || nexti >= r || nextj < 0 || nextj >= c)
			continue;
		if (checked[grid[nexti][nextj] - 'A'] || visited[nexti][nextj])
			continue;

		checked[grid[nexti][nextj] - 'A'] = true;
		visited[nexti][nextj] = true;

		Search(nexti, nextj, len + 1);

		checked[grid[nexti][nextj] - 'A'] = false;
		visited[nexti][nextj] = false;
	}
}

int main() {
	cin >> r >> c;
	
	for (int i = 0; i < r; i++)
		cin >> grid[i];
	
	visited[0][0] = true;
	checked[grid[0][0] - 'A'] = true;
	Search(0, 0, 1);

	cout << maxlen << '\n';
}