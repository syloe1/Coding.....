// https://atcoder.jp/contests/abc486/tasks/abc486_c
/*

s， s + k, s+ 2k 是一条同余链

寻找所有同余链，
    针对每个链， 中间可能分段了， 然后 + 1
1. 按余数分成一条条独立的同余链（`r` 遍历每一条）；
2. 在单条链里面顺着顺序走，用 `in_o` 看有没有被 `.` 断开：
   - 从 `.` 跳到 `o` → 新一段开始，次数 +1
   - 从 `o` 跳到 `.` → 断开，标记 `in_o = false`

一条链里面只要被 `.` 切断一次，就多出一段 `o`，就要多一次操作。
所有链的段数加起来就是答案。
*/
#include <iostream>
#include <string>
using namespace std;
int main() {
  int n, k;
  cin >> n >> k;
  string s;
  cin >> s;
  int ans = 0;

  for (int r = 0; r < k; r++) {
    bool in_o = false;
    for (int pos = r; pos < n; pos += k) {
      if (s[pos] == 'o') {
        if (!in_o) {
          ans++;
          in_o = true;
        }
      } else {
        in_o = false;
      }
    }
  }
  cout << ans << '\n';
  return 0;
}
