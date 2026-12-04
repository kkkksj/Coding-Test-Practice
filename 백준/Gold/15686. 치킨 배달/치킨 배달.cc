#include <iostream>
#include <queue>
#include <cmath>

#define MAXN 50
#define MAXM 13

using namespace std;

struct POS {
	int i, j;
};

int n, m;
int h, c;
int answer;
int grid[MAXN][MAXN];
POS home_list[MAXN * 2 + 1];
POS chicken_list[MAXM + 1];

int CalDist(int home, int chicken) {
	return abs(home_list[home].i - chicken_list[chicken].i) + abs(home_list[home].j - chicken_list[chicken].j);
}

int CalMinD(vector<int> picked) {
	int ret = 0;

	for (int i = 0; i < h; i++) {
		int min_d = MAXN * 2;
		for (int p : picked) {
			int d = CalDist(i, p);
			min_d = min(d, min_d);
		}
		ret += min_d;
	}

	return ret;
}

void SelectM(vector<int> picked, int sz, int num) {
	if (sz == m) {
		answer = min(answer, CalMinD(picked));
		return;
	}

	for (int i = num; i < c; i++) {
		SelectM(picked, sz, i + 1);		// 안 뽑고
		picked.push_back(i);
		SelectM(picked, sz + 1, i + 1);	// 뽑고
		picked.pop_back();
	}
	return;
}

int main() {
	cin >> n >> m;

	int num;
	h = 0, c = 0;
	answer = MAXN * 2 * MAXM;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cin >> num;

			if (num == 1)
				home_list[h++] = { i, j };
			else if (num == 2)
				chicken_list[c++] = { i, j };
		}
	}

	vector<int> picked;
	SelectM(picked, 0, 0);

	cout << answer << '\n';
	
	return 0;
}