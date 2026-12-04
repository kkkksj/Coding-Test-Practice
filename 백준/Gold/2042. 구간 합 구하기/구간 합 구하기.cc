#include <iostream>
#include <vector>

using namespace std;

int n, m, k;
vector<long long> arr;
vector<long long> tree;

long long Init(int node, int start, int end) {
    if (start == end)
        return tree[node] = arr[start];

    int mid = (start + end) / 2;

    long long left = Init(node * 2, start, mid);
    long long right = Init(node * 2 + 1, mid + 1, end);

    return tree[node] = left + right;
}

void Update(int node, int start, int end, int idx, long long diff) {
    if (idx < start || idx > end)
        return;

    tree[node] += diff;

    if (start == end)
        return;

    int mid = (start + end) / 2;

    Update(node * 2, start, mid, idx, diff);
    Update(node * 2 + 1, mid + 1, end, idx, diff);
}

long long Sum(int node, int start, int end, int left, int right) {
    if (right < start || end < left)
        return 0;

    if (left <= start && end <= right)
        return tree[node];

    int mid = (start + end) / 2;

    return Sum(node * 2, start, mid, left, right)
         + Sum(node * 2 + 1, mid + 1, end, left, right);
}

int main() {
    cin >> n >> m >> k;

    arr.resize(n + 1);
    tree.resize(n * 4 + 1);

    for (int i = 1; i <= n; i++)
        cin >> arr[i];

    Init(1, 1, n);

    for (int i = 0; i < m + k; i++) {
        int a, b;
        long long c;

        cin >> a >> b >> c;

        if (a == 1) {
            long long diff = c - arr[b];
            arr[b] = c;

            Update(1, 1, n, b, diff);
        }
        else {
            cout << Sum(1, 1, n, b, (int)c) << '\n';
        }
    }

    return 0;
}