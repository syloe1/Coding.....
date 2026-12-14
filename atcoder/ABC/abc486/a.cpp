// https://atcoder.jp/contests/abc486/tasks/abc486_a

#include <iostream>
using namespace std;
void solve(char s) {
  if (s == 'C') {
    cout << "Charlie\n";
  } else if (s == 'B') {
    cout << "Bravo\n";
  } else if (s == 'A') {
    cout << "Alpha\n";
  }
}

int main() {
  int n;
  string s;
  cin >> n >> s;
  for (int i = 0; i < n; i++) {
    solve(s[i]);
  }
}
