#include <iostream>
#include <queue>

#define MAXN 100000

using namespace std;

struct QINFO {
	int pos, time;

	bool operator<(const QINFO& right) const {
		if (time != right.time)
			return time > right.time;
		return pos > right.pos;
	}
};

int n, k;
int dist[MAXN + 1];

int Dijkstra() {
	priority_queue<QINFO> pq;
	pq.push({ n, 0 });
	dist[n] = 0;

	while (!pq.empty()) {
		QINFO now = pq.top();
		pq.pop();

		if (now.pos == k)
			return now.time;
		if (dist[now.pos] != now.time)
			continue;

		if (now.pos * 2 < MAXN + 1) {
			if (dist[now.pos * 2] > now.time) {
				dist[now.pos * 2] = now.time;
				pq.push({ now.pos * 2, now.time });
			}
		}
		if (now.pos + 1 < MAXN + 1) {
			if (dist[now.pos + 1] > now.time + 1)
			{
				dist[now.pos + 1] = now.time + 1;
				pq.push({ now.pos + 1, now.time + 1 });
			}
		}
		if (now.pos - 1 >= 0) {
			if (dist[now.pos - 1] > now.time + 1)
			{
				dist[now.pos - 1] = now.time + 1;
				pq.push({ now.pos - 1, now.time + 1 });
			}
		}
	}
	return -1;
}

int main() {
	cin >> n >> k;

	for (int i = 0; i < MAXN + 1; i++)
		dist[i] = 1e8;

	int answer = Dijkstra();

	cout << answer << '\n';
}