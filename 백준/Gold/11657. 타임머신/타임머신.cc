
#include <iostream>
#include <vector>

#define INF 1000000000000000000

using namespace std;

struct EDGE {
    int from, to, w;
};

int n, m;
vector<EDGE> edges;
long long dist[501];

bool BellmanFord() {
    dist[1] = 0;

    // 모든 간선을 N-1번 반복하여 최단 거리 갱신
    for (int i = 1; i < n; i++) {
        for (EDGE edge : edges) {
            if (dist[edge.from] == INF)
                continue;

            long long next_dist = dist[edge.from] + edge.w;

            if (dist[edge.to] <= next_dist)
                continue;

            dist[edge.to] = next_dist;
        }
    }

    // N번째에도 갱신된다면 음수 사이클 존재
    for (EDGE edge : edges) {
        if (dist[edge.from] == INF)
            continue;

        if (dist[edge.to] > dist[edge.from] + edge.w)
            return false;
    }

    return true;
}

int main() {
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;

        edges.push_back({a, b, c});
    }

    for (int i = 1; i <= n; i++)
        dist[i] = INF;

    if (!BellmanFord()) {
        cout << -1 << '\n';
        return 0;
    }

    for (int i = 2; i <= n; i++) {
        if (dist[i] == INF)
            cout << -1 << '\n';
        else
            cout << dist[i] << '\n';
    }

    return 0;
}
