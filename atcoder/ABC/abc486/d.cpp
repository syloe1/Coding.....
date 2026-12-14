// https://atcoder.jp/contests/abc486/tasks/abc486_d

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;
using ll = long long;
const ll inf = 1e18;

int main() {
  int n;
  cin >> n;
  vector<ll> l(n + 1), p(n + 1);
  for (int i = 1; i <= n; i++) {
    cin >> l[i] >> p[i];
  }
  // dp[i][j] 处理完前i只怪我， 等级j的最小消耗
  vector<vector<ll>> dp(n + 1, vector<ll>(n + 2, inf));
  dp[0][1] = 0;
  for (int i = 1; i <= n - 1; i++) {
    for (int j = 1; j <= i; j++) { // 打一只怪升级， i只最多i级
      if (dp[i - 1][j] == inf)
        continue;
      if (l[i] > j) {
        dp[i][j] = min(dp[i][j], dp[i - 1][j]);
      } else {
        dp[i][j] = min(dp[i][j], dp[i - 1][j]);
        dp[i][j + 1] = min(dp[i][j + 1], dp[i - 1][j] + p[i]);
      }
    }
  }
  ll ans = inf;
  for (int j = 1; j <= n; j++) {
    if (dp[n - 1][j] != inf && l[n] <= j) {
      ans = min(ans, dp[n - 1][j] + p[n]);
    }
  }
  if (ans == inf) {
    cout << -1 << '\n';
  } else {
    cout << ans << '\n';
  }
  return 0;
}