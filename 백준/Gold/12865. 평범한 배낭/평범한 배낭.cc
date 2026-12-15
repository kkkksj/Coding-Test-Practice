#include <iostream>
#include <algorithm>
#include <vector>
#include <limits.h>

using namespace std;

int n, k;
vector<pair<int, int>> list;

#define max(a, b) a > b ? a : b

struct Info {
	int w, v;
};

int main() {
	cin >> n >> k;
	list.assign(n, {});
	for (int i = 0; i < n; i++)
		cin >> list[i].first >> list[i].second;
	
	vector<int> dp(k + 1, 0);
	for (int i = 0; i < n; i++) {
		int weight = list[i].first;
		int value = list[i].second;

		for (int j = k; j >= weight; j--) 
			dp[j] = max(dp[j], dp[j - weight] + value);	// i안 담거나, i를 담거나 (둘 중 max인 거)
	}
	
	cout << dp[k] << '\n';
}