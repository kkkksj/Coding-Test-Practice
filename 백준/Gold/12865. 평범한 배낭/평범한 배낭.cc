
#include <iostream>
#include <algorithm>

#define MAXK 100000

using namespace std;

int n, k;
int dp[MAXK + 1];

int main() {
    cin >> n >> k;

    for (int i = 0; i < n; i++) {
        int w, v;
        cin >> w >> v;

        // 무게를 큰 값부터 작은 값으로 탐색
        for (int j = k; j >= w; j--) {
            dp[j] = max(dp[j], dp[j - w] + v);
        }
    }

    cout << dp[k] << '\n';

    return 0;
}
