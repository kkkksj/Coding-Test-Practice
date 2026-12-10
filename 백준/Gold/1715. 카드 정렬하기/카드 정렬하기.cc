#include <iostream>
#include <queue>
#include <vector>

#define MAXN 100000

using namespace std;

struct cmp {
    bool operator()(int a, int b) {
        return a > b;
    }
};

int n;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;

    priority_queue<int, vector<int>, cmp> pq;

    for (int i = 0; i < n; i++) {
        int num;
        cin >> num;
        pq.push(num);
    }

    int answer = 0;

    while (pq.size() > 1) {
        int a = pq.top();
        pq.pop();

        int b = pq.top();
        pq.pop();

        int sum = a + b;
        answer += sum;

        pq.push(sum);
    }

    cout << answer << '\n';

    return 0;
}