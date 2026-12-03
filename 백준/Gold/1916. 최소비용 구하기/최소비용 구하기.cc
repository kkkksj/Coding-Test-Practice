#include <iostream>
#include <vector>
#include <queue>

#define MAXN 1001
#define INF 1000000000

using namespace std;

struct Node {
    int city, cost;

    bool operator<(const Node& right) const {
        return cost > right.cost;
    }
};

vector<pair<int, int>> graph[MAXN];
int dist[MAXN];

int Dijkstra(int start, int target) {
    priority_queue<Node> pq;

    for (int i = 0; i < MAXN; i++)
        dist[i] = INF;

    dist[start] = 0;
    pq.push({start, 0});

    while (!pq.empty()) {
        Node now = pq.top();
        pq.pop();

        if (now.cost > dist[now.city])
            continue;

        if (now.city == target)
            return now.cost;

        for (auto next : graph[now.city]) {
            int next_city = next.first;
            int next_cost = now.cost + next.second;

            if (next_cost >= dist[next_city])
                continue;

            dist[next_city] = next_cost;
            pq.push({next_city, next_cost});
        }
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    int a, b, c;

    for (int i = 0; i < m; i++) {
        cin >> a >> b >> c;
        graph[a].push_back({b, c});
    }

    int start, target;
    cin >> start >> target;

    cout << Dijkstra(start, target) << '\n';

    return 0;
}