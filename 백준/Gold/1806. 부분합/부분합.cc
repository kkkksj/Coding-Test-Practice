
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, s;
    cin >> n >> s;

    vector<int> arr(n);

    for (int i = 0; i < n; i++)
        cin >> arr[i];

    int left = 0;
    int sum = 0;
    int answer = n + 1;

    for (int right = 0; right < n; right++) {
        sum += arr[right];

        while (sum >= s) {
            answer = min(answer, right - left + 1);

            sum -= arr[left];
            left++;
        }
    }

    if (answer == n + 1)
        cout << 0 << '\n';
    else
        cout << answer << '\n';

    return 0;
}
