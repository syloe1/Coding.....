// https://atcoder.jp/contests/abc487/tasks/abc487_b
#include <iostream>
using namespace std;
using ll = long long;
int main() {
  ll a, b;
  cin >> a >> b;
  if (2 * a <= b) {
    cout << -1 << '\n';
    return 0;
  }
  double sum = 0;
  double cur = a;
  int cnt = 0;
  while (sum < b) {
    sum += cur;
    cur /= 2.0;
    cnt++;
  }
  cout << cnt << '\n';
  return 0;
}