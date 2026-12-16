// https://ac.nowcoder.com/acm/contest/145255/A
#include <iostream>
#include <string>
using namespace std;
int main() {
  int x;
  string s;
  cin >> x >> s;
  int pos = x - 1;
  char old = s[pos];
  for (char c : {'A', 'B', 'C', 'D'}) {
    if (c != old) {
      s[pos] = c;
      break;
    }
  }
  cout << s << endl;
  return 0;
}
