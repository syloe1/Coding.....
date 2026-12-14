// https://atcoder.jp/contests/abc488/tasks/abc488_c

#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  string s;
  cin >> n >> s;

  int k = 0;
  for (char ch : s) {
    if (ch == '1')
      k++;
  }
  if (k == 0 || k == n) {
    cout << 0 << '\n';
    return 0;
  }
  int cur = 0;
  int max_one = 0;
  for (int i = 0; i < n; i++) {
    if (s[i] == '1')
      cur++;
    if (i < k - 1) {
      continue;
    }
    // 够k长度
    max_one = max(max_one, cur);
    int out = s[i - k + 1];
    if (out == '1')
      cur--;
  }
  cout << k - max_one << '\n';
  return 0;
}