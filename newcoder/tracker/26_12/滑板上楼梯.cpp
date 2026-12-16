// https://www.nowcoder.com/practice/5a8bf70e91f349e89fc34a6a35ff122b?channelPut=tracker2
/*
## 解题思路

### 1. 问题转化

每次可以跳 1 阶或 3 阶，且不能连续跳两次 3 阶。

为了使跳跃次数最少，应该尽可能多地使用 3 阶跳跃。

假设：
- 跳 1 阶的次数为 a
- 跳 3 阶的次数为 b

则有：

a + 3b = n

总跳跃次数为：

ans = a + b

由第一个等式可得：

a = n - 3b

代入答案：

ans = n - 2b

因此，要使 ans 最小，就要使 b 最大。

### 2. 推导 3 阶跳跃的最大次数

由于不能连续跳 3 阶，所以任意两个 3 阶跳跃之间至少需要一次 1 阶跳跃。

因此：

a >= b - 1

又因为：

a + 3b = n

所以：

n - 3b >= b - 1

整理得：

4b <= n + 1

因此：

b <= (n + 1) / 4

这里是整数除法，所以：

b_max = (n + 1) / 4

另外，考虑总高度限制：

3b <= n

得到：

b <= n / 3

但对于所有非负整数 n：

(n + 1) / 4 <= n / 3

所以 n / 3 这个约束是冗余的，可以省略。

### 3. 得到最终答案

将 b_max 代入：

ans = n - 2 * b_max

最终公式：

ans = n - 2 * ((n + 1) / 4)

### 4. 复杂度分析

- 时间复杂度：O(1)，只进行常数次数学运算。
- 空间复杂度：O(1)，只使用常数个变量。

### 5. 注意事项

n 最大为 10^12，超过 int 的范围，因此 C++ 中需要使用 long long。
*/
#include <algorithm>
#include <iostream>

using namespace std;
int main() {
  long long n;
  cin >> n;
  long long b = min(n / 3, (n + 1) / 4);
  long long ans = n - 2 * b;
  cout << ans << endl;
  return 0;
}