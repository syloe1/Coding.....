// https://atcoder.jp/contests/abc484/tasks/abc484_c
/*
题目允许对 A 进行一次操作：
1. 选择 A 中一个元素。
2. 将它删除。
3. 插入到任意位置。
观察这个操作：除了被移动的元素，其他元素的相对顺序完全不会改变。

因此，我们可以利用公共前缀和公共后缀缩小问题范围。
去掉公共前缀和后缀
A = 1 4 2 1
B = 1 1 4 2
只需要判断这两个区间能否通过移动一个元素变成相等。


原问题：
A 经过一次移动操作能否变成 B？

等价问题：
A 删除一个元素后，
能否与 B 删除一个相同数值的元素后完全相等？
*/

#include <iostream>
#include <vector>

using namespace std;

// 判断 longer 删除一个值为 x 的元素后，
// 是否能变成 shorter
bool check(const vector<int> &longer, const vector<int> &shorter, int x) {

  int n = longer.size();
  int k = 0;

  // 找到第一个不同的位置
  while (k < n - 1 && longer[k] == shorter[k]) {
    k++;
  }

  // 被删除的元素必须是 x
  if (longer[k] != x) {
    return false;
  }

  // 删除 longer[k] 后，检查剩余部分
  for (int i = k + 1; i < n; i++) {
    if (longer[i] != shorter[i - 1]) {
      return false;
    }
  }

  return true;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<int> a(n), b(n);

  for (int &x : a)
    cin >> x;
  for (int &x : b)
    cin >> x;

  // 找到第一个不同的位置
  int L = 0;

  while (L < n && a[L] == b[L]) {
    L++;
  }

  // 完全相同，可以移动一个元素再放回原位
  if (L == n) {
    cout << "Yes\n";
    return 0;
  }

  // 情况一：删除 A[L]，再从 B 中删除相同元素
  vector<int> shorterA;

  for (int i = 0; i < n; i++) {
    if (i != L) {
      shorterA.push_back(a[i]);
    }
  }

  if (check(b, shorterA, a[L])) {
    cout << "Yes\n";
    return 0;
  }

  // 情况二：删除 B[L]，再从 A 中删除相同元素
  vector<int> shorterB;

  for (int i = 0; i < n; i++) {
    if (i != L) {
      shorterB.push_back(b[i]);
    }
  }

  if (check(a, shorterB, b[L])) {
    cout << "Yes\n";
    return 0;
  }

  cout << "No\n";

  return 0;
}
