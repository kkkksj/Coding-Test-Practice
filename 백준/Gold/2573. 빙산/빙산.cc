
#include <iostream>
#include <queue>
#include <algorithm>

#define MAXN 300
#define MAXM 300

using namespace std;

int n, m;
int total;
int grid[MAXN][MAXM];
int next_grid[MAXN][MAXM];

int i_list[4] = { -1, 1, 0, 0 };
int j_list[4] = { 0, 0, -1, 1 };

int visited[MAXN][MAXM];
int turn = 0;

struct POS {
    int i, j;
};

int BFS(int i, int j) {
    turn++;

    queue<POS> q;
    q.push({ i, j });
    visited[i][j] = turn;

    int ret = 1;

    while (!q.empty()) {
        POS now = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            int nexti = now.i + i_list[d];
            int nextj = now.j + j_list[d];

            if (nexti < 0 || nexti >= n || nextj < 0 || nextj >= m)
                continue;

            if (visited[nexti][nextj] == turn || grid[nexti][nextj] == 0)
                continue;

            ret++;
            q.push({ nexti, nextj });
            visited[nexti][nextj] = turn;
        }
    }

    return ret;
}

bool Check() {
    // 한 덩어리인지 검사
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] != 0) {
                int ret = BFS(i, j);
                return ret == total;
            }
        }
    }

    return false;
}

void Melt() {
    // 원본 grid를 기준으로 다음 해의 빙산 계산
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 0) {
                next_grid[i][j] = 0;
                continue;
            }

            int melt_h = 0;

            for (int d = 0; d < 4; d++) {
                int nexti = i + i_list[d];
                int nextj = j + j_list[d];

                if (nexti < 0 || nexti >= n || nextj < 0 || nextj >= m)
                    continue;

                if (grid[nexti][nextj] == 0)
                    melt_h++;
            }

            next_grid[i][j] = max(0, grid[i][j] - melt_h);
        }
    }

    // 모든 칸의 계산이 끝난 뒤 한꺼번에 반영
    total = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            grid[i][j] = next_grid[i][j];

            if (grid[i][j] != 0)
                total++;
        }
    }
}

int main() {
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];

            if (grid[i][j] != 0)
                total++;
        }
    }

    int answer = 0;

    while (total) {
        // 두 덩어리 이상으로 분리되었다면 종료
        if (!Check()) {
            cout << answer << '\n';
            return 0;
        }

        Melt();
        answer++;
    }

    // 분리되기 전에 모두 녹은 경우
    cout << 0 << '\n';

    return 0;
}
