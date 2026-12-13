
#include <iostream>

using namespace std;

int n, r, c;

int Search(int size, int r, int c) {
    if (size == 1)
        return 0;

    int half = size / 2;
    int area = half * half;

    if (r < half && c < half)
        return Search(half, r, c);

    if (r < half && c >= half)
        return area + Search(half, r, c - half);

    if (r >= half && c < half)
        return area * 2 + Search(half, r - half, c);

    return area * 3 + Search(half, r - half, c - half);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> r >> c;

    int size = 1 << n;

    cout << Search(size, r, c) << '\n';

    return 0;
}
