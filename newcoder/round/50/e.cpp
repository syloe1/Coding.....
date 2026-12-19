// https://ac.nowcoder.com/acm/contest/85687/E
// ==================== 计算期望 ====================
//
// 核心思想：期望的线性性质 + 指示变量法。
//
// 1. 定义 f[d]：第 d 次向下移动能够发生的概率。
//
//    第 1 次移动一定发生，因此 f[1] = 1。
//
// 2. 分析状态转移：
//
//    每次向下移动后，物块会被随机传送到当前深度的一个节点。
//    由于传送是等概率的，因此物块落在第 d 层任意节点的概率相同。
//
//    第 d 层共有 cnt[d] 个节点，其中 sonCnt[d] 个节点不是叶子节点。
//    只有落在非叶子节点上，下一次向下移动才能继续发生。
//
//    因此，第 d 次移动发生后，第 d+1 次移动能够发生的条件概率为：
//        sonCnt[d] / cnt[d]
//
//    所以：
//        f[d+1] = f[d] * sonCnt[d] / cnt[d]
//
// 3. 为什么答案是所有 f[d] 之和？
//
//    定义指示变量 X[d]：
//        如果第 d 次移动发生，X[d] = 1；
//        如果第 d 次移动没有发生，X[d] = 0。
//
//    那么总移动次数 X 就等于所有指示变量之和：
//        X = X[1] + X[2] + ... + X[maxDepth]
//
//    根据期望的线性性质：
//        E(X) = E(X[1]) + E(X[2]) + ... + E(X[maxDepth])
//
//    又因为 X[d] 只可能取 0 或 1：
//        E(X[d]) = 1 * P(X[d] = 1) + 0 * P(X[d] = 0)
//                = P(X[d] = 1)
//                = f[d]
//
//    因此最终答案为：
//        E(X) = f[1] + f[2] + ... + f[maxDepth]
//
//    注意：期望的线性性质不要求各次移动相互独立。
//
// 4. 模运算：
//
//    除法 a / b 在模 MOD 意义下等价于：
//        a * inv[b] % MOD
//
//    其中 inv[b] 是 b 在模 MOD 意义下的乘法逆元。
//
// ====================
/*
费马小定理 求逆元
这里mod为质数， 用的线性递推预处理逆元。
mod = k * i + r , k = mod / i , r = mod % MOD
k * i + r = 0 mod MOD 同余
r = -k * i mod MOD
inv[i] = -k * inv[r] mod MOD
inv[i] = -(mod / i) * inv[r] % MOD
模运算不能出现负数，`MOD - x % MOD` 就是等价的正数版本：
inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD
- 循环从小到大算 `i`；
- `MOD % i` 一定比 `i` 小，所以 `inv[MOD % i]` 在前面循环已经算好了；
- 所以可以直接拿来用，一遍循环 O (n) 算出 1～n 全部逆元。
inv[1] = 1
*/
#include <iostream>
#include <queue>
#include <vector>

using namespace std;
using ll = long long;
const ll MOD = 998244353;

const int N = 1e6 + 5;
vector<int> adj[N];
ll inv[N];
int cnt[N], son[N];
int depth[N];
void init_inv(int n) {
  inv[1] = 1;
  for (int i = 2; i <= n; i++) {
    inv[i] = MOD - MOD / i * inv[MOD % i] % MOD;
  }
}
int main() {
  int n;
  cin >> n;
  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  init_inv(n);
  // BFS
  queue<pair<int, int>> q;
  // {son, par}
  q.push({1, 0});
  int maxdep = 0;
  while (!q.empty()) {
    auto [u, fa] = q.front();
    q.pop();
    int d = depth[u];
    cnt[d]++;
    bool hasChild = false;
    for (int v : adj[u]) {
      if (v == fa)
        continue;
      hasChild = true;
      depth[v] = d + 1;
      maxdep = max(maxdep, d + 1);
      q.push({v, u});
    }
    if (hasChild)
      son[d]++;
  }
  // cal expect
  ll ans = 0;
  // 第一次向下一定移动
  ll f = 1;
  for (int d = 1; d <= maxdep; d++) {
    ans = (ans + f) % MOD;
    // f[d+1] = f[d] * sonCnt[d] / cnt[d]
    f = f * son[d] % MOD;
    f = f * inv[cnt[d]] % MOD;
  }
  cout << ans << '\n';
  return 0;
}