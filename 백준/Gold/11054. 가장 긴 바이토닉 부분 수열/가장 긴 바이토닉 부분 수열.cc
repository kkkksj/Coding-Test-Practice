#include <iostream>
#include <algorithm>

#define MAXN 1000

using namespace std;

int n;
int arr[MAXN];
int dp_left[MAXN];
int dp_right[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        dp_left[i] = 1;
        dp_right[i] = 1;
    }

    // 왼쪽에서 오른쪽으로 증가하는 부분 수열
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (arr[j] < arr[i])
                dp_left[i] = max(dp_left[i], dp_left[j] + 1);
        }
    }

    // 오른쪽에서 왼쪽으로 증가하는 부분 수열
    for (int i = n - 1; i >= 0; i--) {
        for (int j = n - 1; j > i; j--) {
            if (arr[j] < arr[i])
                dp_right[i] = max(dp_right[i], dp_right[j] + 1);
        }
    }

    int answer = 0;

    for (int i = 0; i < n; i++) {
        answer = max(answer, dp_left[i] + dp_right[i] - 1);
    }

    cout << answer << '\n';

    return 0;
}