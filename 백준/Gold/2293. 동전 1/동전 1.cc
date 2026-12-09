#include <iostream>

#define MAXN 100
#define MAXK 10001

using namespace std;

int n, k;
int coins[MAXN];
int dp[MAXK];

void Search() {
    dp[0] = 1;

    for (int j = 0; j < n; j++) {
        for (int i = coins[j]; i <= k; i++) {
            dp[i] += dp[i - coins[j]];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> k;

    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }

    Search();

    cout << dp[k] << '\n';

    return 0;
}