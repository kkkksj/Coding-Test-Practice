#include <iostream>
#include <vector>
#include <queue>

#define MAXN	800
#define MAXLEN	1000000000

using namespace std;

struct GRAPHINFO {
	int to, w;
};

struct PQINFO {
	int dist, num;

	bool operator<(const PQINFO& right) const {
		if (dist != right.dist)
			return dist > right.dist;
		return num > right.num;
	}
};

int n, p1, p2;
vector<GRAPHINFO> graph[MAXN + 1];
int distfrom1[MAXN + 1];
int distfromp1[MAXN + 1];
int distfromp2[MAXN + 1];

void Dijkstra1() {
	distfrom1[1] = 0;
	priority_queue<PQINFO> pq;
	pq.push({ 0, 1 });

	while (!pq.empty()) {
		PQINFO now = pq.top();
		pq.pop();

		if (now.dist != distfrom1[now.num])
			continue;

		for (GRAPHINFO next : graph[now.num]) {
			if (distfrom1[next.to] <= now.dist + next.w)
				continue;

			distfrom1[next.to] = now.dist + next.w;
			pq.push({ distfrom1[next.to], next.to });
		}
	}
}

void Dijkstrap1() {
	distfromp1[p1] = 0;
	priority_queue<PQINFO> pq;
	pq.push({ 0, p1 });

	while (!pq.empty()) {
		PQINFO now = pq.top();
		pq.pop();

		if (now.dist != distfromp1[now.num])
			continue;

		for (GRAPHINFO next : graph[now.num]) {
			if (distfromp1[next.to] <= now.dist + next.w)
				continue;

			distfromp1[next.to] = now.dist + next.w;
			pq.push({ distfromp1[next.to], next.to });
		}
	}
}

void Dijkstrap2() {
	distfromp2[p2] = 0;
	priority_queue<PQINFO> pq;
	pq.push({ 0, p2 });

	while (!pq.empty()) {
		PQINFO now = pq.top();
		pq.pop();

		if (now.dist != distfromp2[now.num])
			continue;

		for (GRAPHINFO next : graph[now.num]) {
			if (distfromp2[next.to] <= now.dist + next.w)
				continue;

			distfromp2[next.to] = now.dist + next.w;
			pq.push({ distfromp2[next.to], next.to });
		}
	}
}

int main() {
	int e, a, b, c;
	cin >> n >> e;

	for (int i = 0; i < e; i++) {
		cin >> a >> b >> c;
		graph[a].push_back({ b, c });
		graph[b].push_back({ a, c });
	}

	cin >> p1 >> p2;

	for (int i = 0; i < MAXN + 1; i++) {
		distfrom1[i] = MAXLEN;
		distfromp1[i] = MAXLEN;
		distfromp2[i] = MAXLEN;
	}

	Dijkstra1();
	Dijkstrap1();
	Dijkstrap2();

	long long candi1 = (long long)distfrom1[p1] + distfromp1[p2] + distfromp2[n];
	long long candi2 = (long long)distfrom1[p2] + distfromp2[p1] + distfromp1[n];

	long long ans = min(candi1, candi2);
	if (ans >= MAXLEN)
		ans = -1;

	cout << ans << '\n';
}