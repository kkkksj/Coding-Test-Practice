
#include <iostream>
#include <vector>

#define MAXN 500

using namespace std;

int m, n;
int graph[MAXN][MAXN];
int dp[MAXN][MAXN];

int di[4] = {-1, 1, 0, 0};
int dj[4] = {0, 0, -1, 1};

int DFS(int i, int j) {
    // 목적지에 도착하면 경로 1개
    if (i == m - 1 && j == n - 1)
        return 1;

    // 이미 계산한 위치라면 저장된 값 반환
    if (dp[i][j] != -1)
        return dp[i][j];

    // 현재 위치에서 목적지까지의 경로 수
    dp[i][j] = 0;

    for (int d = 0; d < 4; d++) {
        int ni = i + di[d];
        int nj = j + dj[d];

        if (ni < 0 || ni >= m || nj < 0 || nj >= n)
            continue;

        // 현재 위치보다 높이가 낮은 곳으로만 이동
        if (graph[ni][nj] >= graph[i][j])
            continue;

        dp[i][j] += DFS(ni, nj);
    }

    return dp[i][j];
}

int main() {
    cin >> m >> n;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> graph[i][j];
            dp[i][j] = -1;
        }
    }

    cout << DFS(0, 0) << '\n';

    return 0;
}
