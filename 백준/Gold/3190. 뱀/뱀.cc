
#include <iostream>
#include <queue>

#define MAXN 100

using namespace std;

struct POS {
    int i, j;
};

int n, k, l;
int grid[MAXN + 1][MAXN + 1];
bool visited[MAXN + 1][MAXN + 1];

int i_list[4] = { 0, 1, 0, -1 };
int j_list[4] = { 1, 0, -1, 0 };

queue<POS> snake;
queue<pair<int, char>> commands;

int Simulation() {
    int i = 1, j = 1;
    int d = 0;
    int time = 0;

    snake.push({ i, j });
    visited[i][j] = true;

    while (true) {
        time++;

        int nexti = i + i_list[d];
        int nextj = j + j_list[d];

        // 1. 벽 충돌 검사
        if (nexti < 1 || nexti > n || nextj < 1 || nextj > n)
            break;

        // 2. 몸통 충돌 검사
        if (visited[nexti][nextj])
            break;

        // 3. 사과가 없다면 꼬리 제거
        if (grid[nexti][nextj] == 0) {
            POS tail = snake.front();
            snake.pop();

            visited[tail.i][tail.j] = false;
        }
        else {
            grid[nexti][nextj] = 0;
        }

        // 4. 머리 이동
        snake.push({ nexti, nextj });
        visited[nexti][nextj] = true;

        i = nexti;
        j = nextj;

        // 5. 방향 전환
        if (!commands.empty() && commands.front().first == time) {
            char cmd = commands.front().second;
            commands.pop();

            if (cmd == 'D')
                d = (d + 1) % 4;
            else
                d = (d + 3) % 4;
        }
    }

    return time;
}

int main() {
    cin >> n >> k;

    for (int a = 0; a < k; a++) {
        int i, j;
        cin >> i >> j;
        grid[i][j] = 1;
    }

    cin >> l;

    for (int a = 0; a < l; a++) {
        int x;
        char c;
        cin >> x >> c;

        commands.push({ x, c });
    }

    cout << Simulation() << '\n';

    return 0;
}
