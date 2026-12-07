#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

#define MAXN 8

using namespace std;

struct POS {
    int i, j;
};

int n, m;
int answer = 0;
int grid[MAXN][MAXN];

int i_list[4] = {-1, 1, 0, 0};
int j_list[4] = {0, 0, -1, 1};

vector<POS> virus_list;

void BFS() {
    int temp[MAXN][MAXN];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            temp[i][j] = grid[i][j];
        }
    }

    queue<POS> q;

    for (POS virus : virus_list)
        q.push(virus);

    while (!q.empty()) {
        POS now = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            int nexti = now.i + i_list[d];
            int nextj = now.j + j_list[d];

            if (nexti < 0 || nexti >= n || nextj < 0 || nextj >= m)
                continue;

            if (temp[nexti][nextj] != 0)
                continue;

            temp[nexti][nextj] = 2;
            q.push({nexti, nextj});
        }
    }

    int cnt = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (temp[i][j] == 0)
                cnt++;
        }
    }

    answer = max(answer, cnt);
}

void DFS(int cnt, int start) {
    if (cnt == 3) {
        BFS();
        return;
    }

    for (int idx = start; idx < n * m; idx++) {
        int i = idx / m;
        int j = idx % m;

        if (grid[i][j] != 0)
            continue;

        grid[i][j] = 1;
        DFS(cnt + 1, idx + 1);
        grid[i][j] = 0;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];

            if (grid[i][j] == 2)
                virus_list.push_back({i, j});
        }
    }

    DFS(0, 0);

    cout << answer << '\n';

    return 0;
}