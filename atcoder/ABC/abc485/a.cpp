// https://atcoder.jp/contests/abc485/tasks/abc485_a
#include <iostream>
using namespace std;
int main() {
  int a, b;
  cin >> a >> b;
  if (a > 0 && b > 0) {
    cout << "Yes\n";
  } else if (a < 0 && b < 0) {
    cout << "Yes\n";
  } else {
    cout << "No\n";
  }
  return 0;
}