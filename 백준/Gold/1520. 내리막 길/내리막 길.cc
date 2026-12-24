
#include <iostream>

#define MAXN 500

using namespace std;

int m, n;
int grid[MAXN + 1][MAXN + 1];
int dp[MAXN + 1][MAXN + 1];

int i_list[4] = { -1, 1, 0, 0 };
int j_list[4] = { 0, 0, -1, 1 };

int DFS(int i, int j, int nowh) {
    if (i == m - 1 && j == n - 1)
        return 1;

    // 이미 계산한 위치라면 저장된 경로 수 반환
    if (dp[i][j] != -1)
        return dp[i][j];

    // 현재 위치에서 목적지까지의 경로 수 초기화
    dp[i][j] = 0;

    for (int d = 0; d < 4; d++) {
        int nexti = i + i_list[d];
        int nextj = j + j_list[d];

        if (nexti < 0 || nexti >= m || nextj < 0 || nextj >= n)
            continue;

        int nexth = grid[nexti][nextj];

        if (nexth >= nowh)
            continue;

        // 다음 위치에서 목적지까지의 경로 수 누적
        dp[i][j] += DFS(nexti, nextj, nexth);
    }

    return dp[i][j];
}

int main() {
    cin >> m >> n;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
            dp[i][j] = -1;
        }
    }

    cout << DFS(0, 0, grid[0][0]) << '\n';
}
