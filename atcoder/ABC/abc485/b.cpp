// https://atcoder.jp/contests/abc485/tasks/abc485_b

#include <iostream>
#include <string>
#include <vector>

using namespace std;
int main() {
  int n, m;
  cin >> n >> m;
  vector<string> s(n);
  for (int i = 0; i < n; i++)
    cin >> s[i];
  for (int i = 0; i < n; i++) {
    bool f = true;
    for (char c : s[i]) {
      if (c != 'x') {
        f = false;
        break;
      }
    }
    if (f) {
      cout << "Faucet " << i + 1 << '\n';
      return 0;
    }
  }
  for (int j = 0; j < m; j++) {
    bool f = true;
    for (int i = 0; i < n; i++) {
      if (s[i][j] != 'x') {
        f = false;
        break;
      }
    }
    if (f) {
      cout << "Drain " << j + 1 << '\n';
      return 0;
    }
  }
  return 0;
}