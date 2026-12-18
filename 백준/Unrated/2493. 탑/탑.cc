
#include <iostream>
#include <vector>
#include <stack>

using namespace std;

struct INFO {
    int idx, height;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    stack<INFO> st;
    vector<int> answer(n, 0);

    for (int i = 0; i < n; i++) {
        int height;
        cin >> height;

        while (!st.empty() && st.top().height < height)
            st.pop();

        if (!st.empty())
            answer[i] = st.top().idx;

        st.push({i + 1, height});
    }

    for (int a : answer)
        cout << a << ' ';

    return 0;
}
