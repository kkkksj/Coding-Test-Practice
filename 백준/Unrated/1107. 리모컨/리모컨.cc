
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>

using namespace std;

string number;
bool impossible[10];

bool Check(string num) {
    for (char c : num) {
        if (impossible[c - '0'])
            return false;
    }
    return true;
}

int Search() {
    int target = stoi(number);

    // +, - 버튼만 사용하는 경우
    int answer = abs(target - 100);

    // 숫자 버튼으로 직접 입력한 뒤 +, - 버튼을 사용하는 경우
    for (int i = 0; i <= 1000000; i++) {
        string str = to_string(i);

        if (!Check(str))
            continue;

        int cnt = str.size() + abs(target - i);
        answer = min(answer, cnt);
    }

    return answer;
}

int main() {
    cin >> number;

    int n;
    cin >> n;

    int tmp;
    for (int i = 0; i < n; i++) {
        cin >> tmp;
        impossible[tmp] = true;
    }

    cout << Search() << '\n';
}
