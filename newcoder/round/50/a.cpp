// https://ac.nowcoder.com/acm/contest/85687/A

#include <algorithm>
#include <iostream>

using namespace std;
int main() {
  int a, b, x;
  cin >> a >> b >> x;
  if (min(a, b) + x > max(a, b)) {
    puts("YES");
  } else {
    puts("NO");
  }
  return 0;
}