
#include <iostream>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;

struct QINFO {
    int num;
    string cmd;
};

bool visited[10000];

string BFS(int start, int target) {
    fill(visited, visited + 10000, false);

    queue<QINFO> q;
    q.push({ start, "" });
    visited[start] = true;

    while (!q.empty()) {
        QINFO now = q.front();
        q.pop();

        if (now.num == target)
            return now.cmd;

        int next[4];

        // D: 2배
        next[0] = (now.num * 2) % 10000;

        // S: 1 감소, 0이면 9999
        next[1] = (now.num + 9999) % 10000;

        // L: 왼쪽 회전
        next[2] = (now.num % 1000) * 10 + now.num / 1000;

        // R: 오른쪽 회전
        next[3] = (now.num % 10) * 1000 + now.num / 10;

        char cmd[4] = { 'D', 'S', 'L', 'R' };

        for (int d = 0; d < 4; d++) {
            int next_num = next[d];

            if (visited[next_num])
                continue;

            visited[next_num] = true;
            q.push({ next_num, now.cmd + cmd[d] });
        }
    }

    return "";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int a, b;
        cin >> a >> b;

        cout << BFS(a, b) << '\n';
    }

    return 0;
}
