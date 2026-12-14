// https://atcoder.jp/contests/abc486/tasks/abc486_e
/*
题目：图中找边权严格递增的 walk，求边权总和最大值
walk 可以重复顶点，边序列满足 c1 < c2 < c3 ...

DP 定义：
dp[u]：以顶点 u 作为终点，合法的、边严格递增的途径，能拿到的最大总权值

思路：
1. 把所有边按照权值 c 从小到大排序。
   因为要求严格递增，后面走的边必须比前面大。
2. 相同权值的边必须批量处理：
   不能一边算一边更新 dp，否则同 c 的边会互相承接，违反严格 <。
   先全部算出临时候选，放到临时列表 tmp。
3. 对边 (u, v, c)：
   候选1：从 u 的最优路径接上这条边走到 v → dp[u] + c
   候选2：从 v 的最优路径接上这条边走到 u → dp[v] + c
   一条边单独走也被包含在内（初始 dp 全 0，0 + c）
4. 同一批相同 c 的边全部算完候选之后，再统一更新 dp 数组。
5. 过程中维护全局最大值 ans，就是答案。

复杂度：排序 O(M log M)，遍历 O(M)，满足 2e5 范围。
*/

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;
const ll INF = 0;

struct Edge {
  int u, v;
  ll c;
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  cin >> T;
  while (T--) {
    int N, M;
    cin >> N >> M;
    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
      cin >> edges[i].u >> edges[i].v >> edges[i].c;
    }
    // 边按权从小到大排序
    sort(edges.begin(), edges.end(),
         [](const Edge &a, const Edge &b) { return a.c < b.c; });

    vector<ll> dp(N + 1, 0);
    ll ans = 0;
    int i = 0;
    while (i < M) {
      ll curC = edges[i].c;
      vector<pair<int, ll>> tmp;

      // 把所有权等于 curC 的边一次性收集候选，不立刻更新 dp
      while (i < M && edges[i].c == curC) {
        int u = edges[i].u;
        int v = edges[i].v;
        ll cand1 = dp[u] + curC; // 从u出发走这条边到v
        ll cand2 = dp[v] + curC; // 从v出发走这条边到u
        tmp.emplace_back(v, cand1);
        tmp.emplace_back(u, cand2);
        i++;
      }

      // 批量更新 dp
      for (auto [node, val] : tmp) {
        if (val > dp[node]) {
          dp[node] = val;
          if (dp[node] > ans)
            ans = dp[node];
        }
      }
    }
    cout << ans << '\n';
  }
  return 0;
}
