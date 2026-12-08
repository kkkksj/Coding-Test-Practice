#include <iostream>
#include <vector>
#include <queue>

#define MAXN 32001

using namespace std;

int n, m;
vector<int> graph[MAXN];
int indegree[MAXN];

void TopologySort() {
    queue<int> q;

    for (int i = 1; i <= n; i++) {
        if (indegree[i] == 0)
            q.push(i);
    }

    while (!q.empty()) {
        int now = q.front();
        q.pop();

        cout << now << ' ';

        for (int next : graph[now]) {
            indegree[next]--;

            if (indegree[next] == 0)
                q.push(next);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;

    int a, b;

    for (int i = 0; i < m; i++) {
        cin >> a >> b;

        graph[a].push_back(b);
        indegree[b]++;
    }

    TopologySort();

    return 0;
}