
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int l, c;
vector<char> arr;

void Search(int num, int sz, string str) {
    if (sz == l) {
        int vowel = 0;
        int consonant = 0;

        for (char ch : str) {
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                vowel++;
            }
            else {
                consonant++;
            }
        }

        if (vowel >= 1 && consonant >= 2)
            cout << str << '\n';

        return;
    }

    for (int i = num + 1; i < c; i++) {
        Search(i, sz + 1, str + arr[i]);
    }
}

int main() {
    cin >> l >> c;

    char ch;
    for (int i = 0; i < c; i++) {
        cin >> ch;
        arr.push_back(ch);
    }

    sort(arr.begin(), arr.end());

    Search(-1, 0, "");
}
