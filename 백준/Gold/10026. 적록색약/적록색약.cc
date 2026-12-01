#include <iostream>
#include <string>
#include <queue>

#define MAXN 100

using namespace std;

struct Info {
    int i, j;
};

int n;
string grid[MAXN];
bool visited[MAXN][MAXN];

int i_list[4] = {-1, 1, 0, 0};
int j_list[4] = {0, 0, -1, 1};

void BFS(int si, int sj) {
    queue<Info> q;
    q.push({si, sj});
    visited[si][sj] = true;

    char color = grid[si][sj];

    while (!q.empty()) {
        Info now = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            int nexti = now.i + i_list[d];
            int nextj = now.j + j_list[d];

            if (nexti < 0 || nexti >= n || nextj < 0 || nextj >= n)
                continue;

            if (visited[nexti][nextj])
                continue;

            if (grid[nexti][nextj] != color)
                continue;

            visited[nexti][nextj] = true;
            q.push({nexti, nextj});
        }
    }
}

int CountArea() {
    int cnt = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (visited[i][j])
                continue;

            BFS(i, j);
            cnt++;
        }
    }

    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;

    for (int i = 0; i < n; i++)
        cin >> grid[i];

    // 적록색약이 아닌 경우
    int normal = CountArea();

    // 방문 배열 초기화, G를 R로 변경
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            visited[i][j] = false;

            if (grid[i][j] == 'G')
                grid[i][j] = 'R';
        }
    }

    // 적록색약인 경우
    int blind = CountArea();

    cout << normal << ' ' << blind << '\n';

    return 0;
}