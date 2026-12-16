// https://atcoder.jp/contests/abc483/tasks/abc483_b
#include <iostream>
#include <vector>
using namespace std;
struct Card {
  int id;
  bool up;
};
int main() {
  int n, q;
  cin >> n >> q;
  vector<Card> st(n);
  for (int i = 0; i < n; i++) {
    st[i] = {i + 1, true};
  }
  for (int i = 0; i < q; i++) {
    int k;
    cin >> k;
    int l = 0, r = k - 1;
    while (l <= r) {
      swap(st[l], st[r]);
      st[l].up = !st[l].up;
      if (l != r) {
        st[r].up = !st[r].up;
      }
      l++;
      r--;
    }
  }
  for (auto &c : st) {
    if (c.up)
      cout << c.id << '\n';
    else
      cout << -c.id << '\n';
  }
  return 0;
}