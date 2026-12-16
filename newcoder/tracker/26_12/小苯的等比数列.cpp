// https://www.nowcoder.com/practice/bae98dd4dba84c0c922d3a3d9c745fa7?channelPut=tracker2

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int MAX = 200000;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  vector<int> cnt(MAX + 1, 0);
  for (int i = 0; i < n; ++i) {
    int a;
    cin >> a;
    cnt[a]++;
  }

  int ans = *max_element(cnt.begin(), cnt.end());

  for (int x = 1; x <= MAX; ++x) {
    if (cnt[x] == 0)
      continue;
    for (int k = 2; 1LL * x * k <= MAX; ++k) {
      long long cur = x;
      int len = 0;
      while (cur <= MAX && cnt[cur]) {
        len++;
        cur *= k;
      }
      ans = max(ans, len);
    }
  }
  cout << ans << endl;
  return 0;
}
// g++ -std=c++17 sol.cpp -O2 -o sol
