
#include <iostream>
#include <queue>
#include <vector>
#include <cmath>

#define MAXN 50

using namespace std;

struct POS {
    int i, j;
};

int n, l, r;
int A[MAXN][MAXN];
bool visited[MAXN][MAXN];

int i_list[4] = { -1, 1, 0, 0 };
int j_list[4] = { 0, 0, -1, 1 };

bool BFS(int i, int j) {
    queue<POS> q;
    vector<POS> group;

    q.push({ i, j });
    group.push_back({ i, j });
    visited[i][j] = true;

    int sum = A[i][j];

    while (!q.empty()) {
        POS now = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            int nexti = now.i + i_list[d];
            int nextj = now.j + j_list[d];

            if (nexti < 0 || nexti >= n || nextj < 0 || nextj >= n)
                continue;

            if (visited[nexti][nextj])
                continue;

            int diff = abs(A[now.i][now.j] - A[nexti][nextj]);

            if (diff < l || diff > r)
                continue;

            visited[nexti][nextj] = true;
            q.push({ nexti, nextj });
            group.push_back({ nexti, nextj });

            sum += A[nexti][nextj];
        }
    }

    // 연합을 이루는 나라가 1개라면 인구 이동 없음
    if (group.size() == 1)
        return false;

    // 연합의 평균 인구 계산
    int avg = sum / group.size();

    // 연합에 속한 모든 나라의 인구 갱신
    for (POS p : group)
        A[p.i][p.j] = avg;

    return true;
}

int Simulation() {
    int answer = 0;

    while (true) {
        // 매일 방문 배열 초기화
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                visited[i][j] = false;

        bool moved = false;

        // 모든 나라를 순회하며 연합 구성
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (visited[i][j])
                    continue;

                if (BFS(i, j))
                    moved = true;
            }
        }

        // 인구 이동이 없으면 종료
        if (!moved)
            break;

        answer++;
    }

    return answer;
}

int main() {
    cin >> n >> l >> r;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> A[i][j];

    cout << Simulation() << '\n';

    return 0;
}
