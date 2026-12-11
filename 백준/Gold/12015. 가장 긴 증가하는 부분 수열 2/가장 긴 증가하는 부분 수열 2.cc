#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<int> lis;

    for (int i = 0; i < n; i++) {
        int num;
        cin >> num;

        auto it = lower_bound(lis.begin(), lis.end(), num);

        if (it == lis.end())
            lis.push_back(num);
        else
            *it = num;
    }

    cout << lis.size() << '\n';

    return 0;
}