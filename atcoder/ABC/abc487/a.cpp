// https://atcoder.jp/contests/abc487/tasks/abc487_a

#include <iostream>
using namespace std;
using ll = long long;
int main() {
  double a, b;
  cin >> a >> b;
  if (a * 2.54 > b) {
    cout << "A\n";
  } else {
    cout << "B\n";
  }
  return 0;
}