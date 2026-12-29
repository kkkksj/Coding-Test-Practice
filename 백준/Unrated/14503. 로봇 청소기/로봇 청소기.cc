
#include <iostream>

#define MAXN 50

using namespace std;

int n, m;
int grid[MAXN][MAXN];

// 북, 동, 남, 서
int i_list[4] = { -1, 0, 1, 0 };
int j_list[4] = { 0, 1, 0, -1 };

int main() {
    cin >> n >> m;

    int r, c, d;
    cin >> r >> c >> d;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
        }
    }

    int answer = 0;

    while (true) {
        // 1. 현재 칸이 청소되지 않았다면 청소
        if (grid[r][c] == 0) {
            grid[r][c] = 2;
            answer++;
        }

        bool found = false;

        // 2. 주변 4칸에 청소되지 않은 빈 칸이 있는지 확인
        for (int k = 0; k < 4; k++) {
            int nr = r + i_list[k];
            int nc = c + j_list[k];

            if (grid[nr][nc] == 0) {
                found = true;
                break;
            }
        }

        if (!found) {
            // 3. 청소할 칸이 없다면 방향 유지 후진
            int back = (d + 2) % 4;

            int nr = r + i_list[back];
            int nc = c + j_list[back];

            // 후진할 수 없다면 종료
            if (grid[nr][nc] == 1)
                break;

            r = nr;
            c = nc;
        }
        else {
            // 4. 반시계 방향으로 90도 회전
            d = (d + 3) % 4;

            int nr = r + i_list[d];
            int nc = c + j_list[d];

            // 앞쪽 칸이 청소되지 않았다면 전진
            if (grid[nr][nc] == 0) {
                r = nr;
                c = nc;
            }
        }
    }

    cout << answer << '\n';

    return 0;
}
