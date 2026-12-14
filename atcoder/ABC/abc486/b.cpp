// https://atcoder.jp/contests/abc486/tasks/abc486_b

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;
int main() {
  int n, m;
  cin >> n >> m;
  vector<int> field(n);
  for (int i = 0; i < n; i++) {
    cin >> field[i];
  }
  for (int i = 0; i < m; i++) {
    int x, y;
    cin >> x >> y;
    for (auto &num : field) {
      if (num == x) {
        num = y;
        break;
      }
    }
  }
  sort(field.begin(), field.end());
  for (int i = 0; i < field.size(); i++) {
    if (i > 0) {
      cout << " ";
    }
    cout << field[i];
  }
  cout << endl;
  return 0;
}