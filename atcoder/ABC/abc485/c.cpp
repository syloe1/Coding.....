// https: // atcoder.jp/contests/abc485/tasks/abc485_c
/*
注意处理边界， 不是所有色块， 左右都有东西
*/
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;
int main() {
  int n;
  cin >> n;
  vector<int> c(n + 2); // 1-based, c[n+1] 为哨兵
  for (int i = 1; i <= n; i++) {
    cin >> c[i];
  }
  vector<int> l(n + 2, 0);
  int last = 0;
  for (int i = 1; i <= n; i++) {
    if (c[i] != c[i - 1]) {
      last = i - 1;
    }
    l[i] = last;
  }
  vector<int> r(n + 2, n + 1);
  last = n + 1;
  for (int i = n; i >= 1; i--) {
    if (c[i] != c[i + 1]) {
      last = i + 1;
    }
    r[i] = last;
  }
  for (int i = 1; i <= n; i++) {
    int ans;
    bool hasL = (l[i] != 0);
    bool hasR = (r[i] != n + 1);
    if (hasL && hasR) {
      ans = min(i - l[i], r[i] - i);
    } else if (hasL) {
      ans = i - l[i];
    } else {
      ans = r[i] - i;
    }
    cout << ans;
    if (i < n)
      cout << ' ';
  }
  cout << '\n';
  return 0;
}