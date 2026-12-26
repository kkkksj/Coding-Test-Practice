
#include <iostream>
#include <vector>
#include <algorithm>

#define MAXN 2000

using namespace std;

int n;
vector<int> arr;

int main() {
    cin >> n;

    int ai;
    for (int i = 0; i < n; i++) {
        cin >> ai;
        arr.push_back(ai);
    }

    sort(arr.begin(), arr.end());

    int answer = 0;

    // 좋은 수인지 확인할 대상
    for (int k = 0; k < n; k++) {
        int left = 0;
        int right = n - 1;

        while (left < right) {
            // 자기 자신은 두 수의 합에 포함할 수 없음
            if (left == k) {
                left++;
                continue;
            }

            if (right == k) {
                right--;
                continue;
            }

            long long sum = (long long)arr[left] + arr[right];

            if (sum == arr[k]) {
                answer++;
                break;
            }
            else if (sum < arr[k]) {
                left++;
            }
            else {
                right--;
            }
        }
    }

    cout << answer << '\n';

    return 0;
}
