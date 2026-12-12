/*
https://www.nowcoder.com/practice/bc014143551e4db492658aec74261ea1?channelPut=tracker2
共有 n 名士兵，第 i 名士兵战力为 v_i。
如果选中士兵 i 加入战团，则要求战团总人数 |S| ≤ s_i；不选中则无要求。

选出若干士兵组成战团，满足：
所有被选中的士兵 i，都满足战团人数 |S| ≤ s_i。
目标：战团总战力 sum(v_i) 尽可能大，输出最大总战力。

【输入】
第一行：整数 n (1 ≤ n ≤ 10^5)
接下来 n 行，每行两个整数 v_i, s_i (1 ≤ v_i ≤ 1e9，1 ≤ s_i ≤ n)

【输出】
一个整数，合法战团能达到的最大战力。
*/
/*
【核心思路】
排序 + 贪心 + 小根堆（优先队列）

一、问题转化

假设最终选择了 k 名士兵。

由于每个被选中的士兵 i 都要求战团人数不超过 si，
因此必须满足：

    对于所有被选中的士兵，都有 si >= k。

我们的目标是：
在满足上述条件的情况下，使战力总和最大。

二、贪心策略

按照士兵的限制值 s 从大到小排序。

然后依次枚举每个士兵：

1. 将当前士兵加入候选集合。
2. 使用小根堆维护候选士兵的战力。
3. 当前士兵的限制值为 s，说明所有已经加入候选集合的士兵都满足 si >= s。
4. 因此，当前最多只能选择 s 名士兵。
5. 如果堆中人数超过 s，就不断删除战力最小的士兵。
6. 更新当前最大战力。

三、为什么使用小根堆？

因为我们希望在人数限制内，保留战力最高的士兵。

当候选人数超过限制时：
直接删除战力最小的士兵。

小根堆可以在 O(log n) 时间内找到并删除最小战力。

同时使用 sum 变量维护当前堆中所有士兵的战力总和，避免每次重新计算。

四、正确性证明

假设当前处理到的士兵限制值为 s。

由于已经按照 s 降序排序，
所以当前候选集合中的所有士兵都满足：

    si >= s

因此，从当前候选集合中任意选择不超过 s 名士兵，都满足所有人的限制要求。

为了让战力总和最大：
应该保留战力最高的 s 名士兵。

小根堆通过不断删除最小战力，
恰好保证了这一点。

随着排序遍历，每个可能的限制值都会被考虑。
因此，所有可能的最优选择都不会被遗漏。

最终取所有状态中的最大战力即可。

五、复杂度分析

排序：
    O(n log n)

每个士兵最多入堆一次、出堆一次：
    O(n log n)

总时间复杂度：
    O(n log n)

空间复杂度：
    O(n)

六、算法模板总结

1. 排序：确定当前合法的候选集合。
2. 小根堆：维护当前最优的 K 个元素。
3. sum：维护当前集合的价值总和。
4. 超过限制：删除最小价值元素。
5. ans：记录所有状态中的最大价值。

【记忆关键词】

排序 + 小根堆 + 删除最小值 + 维护最大总和
*/

#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

using ll = long long;

struct Soldier {
  ll v;
  int s;
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<Soldier> a(n);

  for (int i = 0; i < n; i++) {
    cin >> a[i].v >> a[i].s;
  }

  // 按照 s 从大到小排序
  sort(a.begin(), a.end(),
       [](const Soldier &x, const Soldier &y) { return x.s > y.s; });

  // 小根堆：堆顶是当前最小战力
  priority_queue<ll, vector<ll>, greater<ll>> pq;

  ll sum = 0;
  ll ans = 0;

  for (const auto &soldier : a) {
    pq.push(soldier.v);
    sum += soldier.v;

    // 人数超过当前限制，删除战力最小的士兵
    while ((int)pq.size() > soldier.s) {
      sum -= pq.top();
      pq.pop();
    }

    ans = max(ans, sum);
  }

  cout << ans << '\n';

  return 0;
}
