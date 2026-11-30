#include <string>
#include <vector>
#include <algorithm>

using namespace std;

bool cmp(vector<int>& a, vector<int>& b) {
    if (a[1] != b[1])
        return a[1] < b[1];

    return a[0] < b[0];
}

int solution(vector<vector<int>> targets) {
    sort(targets.begin(), targets.end(), cmp);

    int answer = 0;
    int end = -1;

    for (auto target : targets) {
        int s = target[0];
        int e = target[1];

        if (s >= end) {
            answer++;
            end = e;
        }
    }

    return answer;
}