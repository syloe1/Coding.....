// https://atcoder.jp/contests/abc488/tasks/abc488_b
#include <iostream>
using namespace std;
int main() {
  string s;
  cin >> s;
  bool vs[26] = {false};
  for (char c : s) {
    vs[c - 'a'] = true;
  }
  for (int i = 0; i < 26; i++) {
    if (vs[i])
      cout << (char)('a' + i);
  }
  return 0;
}
