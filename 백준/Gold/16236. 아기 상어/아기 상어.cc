
#include <iostream>
#include <queue>
#include <algorithm>

#define MAXN 20

using namespace std;

struct POS {
    int i, j, dist;
};

int n;
int grid[MAXN][MAXN];
bool visited[MAXN][MAXN];

int i_list[4] = {-1, 1, 0, 0};
int j_list[4] = {0, 0, -1, 1};

int shark_i, shark_j;
int shark_size = 2;
int eat_cnt = 0;
int answer = 0;

bool BFS() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            visited[i][j] = false;
        }
    }

    queue<POS> q;
    q.push({shark_i, shark_j, 0});
    visited[shark_i][shark_j] = true;

    int min_dist = 1000000000;
    int target_i = -1;
    int target_j = -1;

    while (!q.empty()) {
        POS now = q.front();
        q.pop();

        if (now.dist > min_dist)
            break;

        if (grid[now.i][now.j] > 0 && grid[now.i][now.j] < shark_size) {
            if (now.dist < min_dist ||
                (now.dist == min_dist && now.i < target_i) ||
                (now.dist == min_dist && now.i == target_i && now.j < target_j)) {
                min_dist = now.dist;
                target_i = now.i;
                target_j = now.j;
            }
        }

        for (int d = 0; d < 4; d++) {
            int nexti = now.i + i_list[d];
            int nextj = now.j + j_list[d];

            if (nexti < 0 || nexti >= n || nextj < 0 || nextj >= n)
                continue;

            if (visited[nexti][nextj])
                continue;

            if (grid[nexti][nextj] > shark_size)
                continue;

            visited[nexti][nextj] = true;
            q.push({nexti, nextj, now.dist + 1});
        }
    }

    if (target_i == -1)
        return false;

    answer += min_dist;

    shark_i = target_i;
    shark_j = target_j;

    grid[target_i][target_j] = 0;

    eat_cnt++;

    if (eat_cnt == shark_size) {
        shark_size++;
        eat_cnt = 0;
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];

            if (grid[i][j] == 9) {
                shark_i = i;
                shark_j = j;
                grid[i][j] = 0;
            }
        }
    }

    while (BFS()) {
    }

    cout << answer << '\n';

    return 0;
}
