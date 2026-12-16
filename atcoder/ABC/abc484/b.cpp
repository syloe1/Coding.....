// https://atcoder.jp/contests/abc484/tasks/abc484_b

#include <iostream>
using namespace std;

int main() {
  int K;
  cin >> K;
  bool has9 = false;
  int minv = 10; // 球最大是9，初始设成比9大就行

  for (int i = 0; i < K; ++i) {
    int x;
    cin >> x;
    if (x == 9)
      has9 = true;
    if (x < minv)
      minv = x;
  }

  if (!has9) {
    cout << -1 << endl;
  } else {
    cout << minv << endl;
  }
  return 0;
}
