// https://ac.nowcoder.com/acm/contest/145255/C
/*
我们希望：

a * b * c ≡ x (mod 1000)
可以尝试固定两个数，使它们的乘积模 1000 等于 1。
因为：
1001 ≡ 1 (mod 1000)
2001 ≡ 1 (mod 1000)
所以：
1001 * 2001 ≡ 1 * 1 ≡ 1 (mod 1000)
根据模运算性质：
(a * b * c) % 1000
= ((a % 1000) * (b % 1000) * (c % 1000)) % 1000
因此：
1001 * 2001 * c ≡ c (mod 1000)
只需要让：c % 1000 = x
*/
#include <iostream>
using namespace std;

int main() {
  int x;
  cin >> x;

  int a = 1001;
  int b = 2001;
  int c = 1000 + x;

  cout << a << " " << b << " " << c << '\n';

  return 0;
}
