// https://ac.nowcoder.com/acm/contest/85687/F
/*
题目：无限二维整数网格上的连通块数量

一、问题转化：从原点出发能到达哪些点？

设合法移动向量集合为：

    S = {(a, b) | a, b 为整数，且 a² + b² = R}

每次移动相当于给当前位置加上一个合法向量。

由于移动规则只与坐标差有关，与当前位置无关，因此整个图具有平移不变性。

我们只需要研究从原点 (0, 0) 出发能够到达的所有点。

设这些点构成集合 L，那么：

    L = 所有合法移动向量的整数线性组合

也就是说：

    L = {k1*v1 + k2*v2 + ... + kn*vn | ki ∈ Z}

对于任意起点 P，它所在的连通块就是：

    P + L

因此，整个问题转化为：

    求 Z² 中不同的 P + L 有多少个。

这些集合称为 L 在 Z² 中的陪集，其数量称为子群指数：

    [Z² : L]

这就是题目要求的连通块数量。


二、如何判断答案是否为无穷？

从几何上看，L 是由所有合法移动向量生成的整数格。

分两种情况：

1. 移动向量不能张成整个二维平面（秩不足 2）。

   - 没有合法移动向量：每个点都是独立连通块。
   - 所有合法移动向量共线：只能沿某个方向移动，平面上仍有无穷多个连通块。

   因此答案为 inf。

2. 至少存在两个线性无关的移动向量（秩为 2）。

   此时 L 是二维整数格的子群，连通块数量有限。


三、核心数学结论：两两叉积的 gcd

假设合法移动向量为：

    v1 = (a1, b1)
    v2 = (a2, b2)
    ...
    vn = (an, bn)

任意两个向量的叉积（二维行列式）为：

    cross(vi, vj) = ai * bj - bi * aj

几何意义：

    |cross(vi, vj)| 表示两个向量围成的平行四边形面积。

对于这些向量生成的二维整数格，其子群指数满足：

    [Z² : L] = gcd(|cross(vi, vj)|)，其中 i < j

因此：

    连通块数量 = 所有两两叉积绝对值的 gcd

如果最终 gcd = 0，说明所有向量共线，秩不足 2，答案为 inf。

注意：这里必须枚举所有合法向量之间的两两叉积，
不能只随便选择两个向量计算。


四、算法实现

1. 枚举所有满足 x² + y² = R 的整数解。

   由于移动向量的正负方向都可以移动，
   只需要枚举 x >= 0 的情况。

   对于每个 x：

       t = R - x²
       y = sqrt(t)

   使用整数调整修正浮点数精度误差。

   最后必须判断：

       y * y == t

   只有 t 是完全平方数时，(x, y) 才是合法向量。

   将 (x, y) 和 (x, -y) 加入向量集合。
   当 y = 0 时只加入一次即可。

2. 如果没有合法向量，返回 -1，表示 inf。

3. 枚举所有 i < j，计算两两叉积的绝对值，
   使用 gcd 求它们的最大公约数。

4. 如果 gcd = 0，说明所有向量共线，返回 -1。

5. 否则返回 gcd，即连通块数量。


五、复杂度分析

设 K 为合法移动向量的数量。

枚举 x 的范围为：

    0 <= x <= sqrt(R)

每次判断完全平方数的操作为 O(1)（整数平方根修正次数很少）。

枚举所有两两叉积：

    O(K²)

总时间复杂度：

    O(sqrt(R) + K²)

空间复杂度：

    O(K)

本题 R <= 10¹⁰，因此最多枚举约 10⁵ 个 x。


六、容易出错的地方

1. sqrtl(t) 得到的是浮点数平方根，不能直接认为 t 是完全平方数。

   必须检查 y * y == t，否则会把非法移动向量加入集合。

2. 不能只判断是否存在合法向量。

   即使存在移动向量，如果所有向量共线，仍然有无穷多个连通块。

3. 叉积必须取绝对值后求 gcd。

4. gcd 初始值设为 0：

       g = gcd(g, abs(cross))

   这样可以逐步计算所有叉积的 gcd。


核心记忆：

    合法移动向量
        ↓
    生成整数子群 L
        ↓
    连通块数量 = [Z² : L]
        ↓
    二维整数格指数 = 所有两两行列式绝对值的 gcd
        ↓
    gcd = 0  => inf
    gcd > 0  => gcd

*/

#include <algorithm>
#include <cmath>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

using namespace std;
using ll = long long;

ll solve(ll R) {
  vector<pair<ll, ll>> v;
  // 枚举x判断 r - x * x 是不是完全平方数
  for (ll x = 0; x * x <= R; x++) {
    ll t = R - x * x;
    ll y = sqrtl(t);
    while (y * y < t)
      y++;
    while (y * y > t)
      y--;
    if (y * y != t)
      continue;
    v.push_back({x, y});
    if (y != 0) {
      v.push_back({x, -y});
    }
  }
  if (v.empty())
    return -1;
  ll g = 0;
  int n = v.size();
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      ll cross = v[i].first * v[j].second - v[i].second * v[j].first;
      g = gcd(g, abs(cross));
    }
  }
  // 所有向量共线
  if (g == 0)
    return -1;
  return g;
}
int main() {
  int t;
  cin >> t;
  while (t--) {
    ll R;
    cin >> R;
    ll ans = solve(R);
    if (ans == -1) {
      cout << "inf\n";
    } else {
      cout << ans << '\n';
    }
  }
  return 0;
}