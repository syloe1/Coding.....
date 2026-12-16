// https://ac.nowcoder.com/acm/contest/145255/B
// 构造题
#include <iostream>
using namespace std;

int main() {
  long long x;
  cin >> x;
  if (x % 2 == 0) {
    cout << 4 << " " << 4 << " " << x - 8 << endl;
  } else {
    cout << 4 << " " << 9 << " " << x - 13 << endl;
  }
  return 0;
}
