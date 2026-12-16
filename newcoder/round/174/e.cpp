// https://ac.nowcoder.com/acm/contest/145255/E
/*
# 解题思路

## 一、核心观察

题目给定一棵基环树，要求为每条边指定方向，使得从 x 到 y
恰好存在两条不同的有向简单路径。

基环树具有以下性质：
- 图中恰好存在一个环。
- 环外的部分都是树。
- 任意两个节点之间最多存在两条不同的无向简单路径。

因此，我们可以先找到环，再判断 x 和 y 分别属于环上的哪个节点所对应的树枝。

## 二、判断是否有解

定义：
- a：从 x 所在的树枝到达环时，第一个遇到的环上节点。
- b：从 y 所在的树枝到达环时，第一个遇到的环上节点。

如果 x 或 y 本身就在环上，那么对应节点就是它自己。

分两种情况：

1. 如果 a == b：

   x 和 y 位于同一棵以环上节点为根的树中。

   树中任意两点之间只有一条简单路径。另一条路径如果试图经过环，就必须重复经过环上的根节点，不满足简单路径的要求。

   因此无解，输出 -1。

2. 如果 a != b：

   环上 a 到 b 存在两条不同的简单路径，分别沿环的两个方向前进。

   再加上 x 到 a 的树枝路径以及 b 到 y
的树枝路径，就能构造出两条不同的简单路径。

   因此一定有解。

核心判断条件：

a != b 时有解，否则无解。

## 三、算法流程

### 1. 拓扑剥离找环

利用度数为 1 的节点一定不在环上的性质，使用拓扑排序剥离树枝：

1. 统计每个节点的度数。
2. 将所有度数为 1 的节点加入队列。
3. 不断取出队首节点，将其标记为已删除。
4. 删除该节点后，更新相邻节点的度数。
5. 如果相邻节点的度数变为 1，则加入队列。

最终没有被删除的节点就是环上的节点。

### 2. 提取环

从任意一个环上节点开始，沿着环不断寻找下一个环上节点。

由于环上每个节点恰好有两条环边，因此排除上一个节点后，剩下的环上邻居就是下一个节点。

将环上节点按照遍历顺序保存到 cycle 数组中。

### 3. 多源 BFS 确定环上根节点

将所有环上节点同时作为 BFS 的起点。

维护两个数组：

- parent[u]：节点 u 在树枝上的父节点。
- root[u]：节点 u 所属树枝对应的环上根节点。

初始化时，对于每个环上节点 u：

- root[u] = u
- parent[u] = u

然后进行 BFS。

遍历到尚未访问的节点 v 时：

- root[v] = root[u]
- parent[v] = u

最终得到：

- a = root[x]
- b = root[y]

如果 a == b，输出 -1。

### 4. 构造树枝上的边方向

分成两部分处理。

**第一部分：x 到 a**

从 x 开始，不断沿 parent 数组向上移动，直到到达 a。

对于每条边，将方向设置为：

当前节点 -> 父节点

这样就保证了从 x 可以到达 a。

**第二部分：b 到 y**

从 y 开始，不断沿 parent 数组向上移动，直到到达 b。

对于每条边，将方向设置为：

父节点 -> 当前节点

这样就保证了从 b 可以到达 y。

### 5. 构造环上的边方向

将环上节点按照顺序保存在 cycle 数组中，并建立 pos 数组记录每个环上节点在 cycle
中的位置。

假设：

a = cycle[ia]
b = cycle[ib]

环上存在两个方向：

- 顺时针：从 a 开始，不断向后遍历，直到 b。
- 逆时针：从 a 开始，不断向前遍历，直到 b。

将两个方向上的边都设置为从 a 指向 b。

这样就构造出了两条不同的有向路径。

### 6. 处理剩余边

对于尚未指定方向的边，任意选择一个方向即可。

因为这些边不属于从 x 到 y 的两条目标路径，不会影响答案。

最后按照输入顺序输出所有边的方向。

## 四、正确性证明

当 a == b 时，x 和 y 位于同一棵树枝中。

树枝中 x 到 y
只有唯一一条简单路径。若想通过环构造另一条路径，必然需要重复经过环上的根节点，因此不可能存在第二条简单路径。

当 a != b 时，x 到 a 和 b 到 y 的树枝路径都是唯一的。

由于基环树中存在唯一一个环，环上 a 到 b
恰好存在两条不同的简单路径，分别沿环的两个方向前进。

算法将：
- x 到 a 的树枝边全部定向为 x 指向 a。
- b 到 y 的树枝边全部定向为 b 指向 y。
- 环上的两段路径全部定向为 a 指向 b。

因此，两条环上路径都可以与两侧树枝路径连接，形成两条不同的 x 到 y 有向简单路径。

同时，基环树中不存在第三条无向简单路径，因此也不可能产生第三条有向简单路径。

综上，算法构造出的方向满足题目要求。

## 五、复杂度分析

设节点数为 n，由于基环树的边数也为 n，因此：

| 操作 | 时间复杂度 |
|---|---|
| 建图 | O(n) |
| 拓扑剥离找环 | O(n) |
| 提取环 | O(n) |
| 多源 BFS | O(n) |
| 构造树枝方向 | O(n) |
| 构造环上方向 | O(n) |
| 输出答案 | O(n) |

总时间复杂度：O(n)

总空间复杂度：O(n)

可以满足 n <= 2 * 10^5 的数据范围。

## 六、涉及的算法知识点

1. 基环树的结构性质。
2. 拓扑排序与度数剥离。
3. 多源 BFS。
4. 树上父节点关系。
5. 图论中的路径构造与边定向。

核心思想：先利用基环树的结构判断是否存在两条简单路径，再分别对树枝和环上的边进行定向，最终在线性时间内完成构造。
*/
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Edge {
  int to, id;
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, x, y;
  cin >> n >> x >> y;

  vector<vector<Edge>> g(n + 1);
  vector<int> U(n), V(n), deg(n + 1);

  for (int i = 0; i < n; i++) {
    cin >> U[i] >> V[i];

    g[U[i]].push_back({V[i], i});
    g[V[i]].push_back({U[i], i});

    deg[U[i]]++;
    deg[V[i]]++;
  }

  // 1. 拓扑剥离，找到环
  queue<int> q;
  vector<bool> removed(n + 1, false);

  for (int i = 1; i <= n; i++) {
    if (deg[i] == 1) {
      q.push(i);
    }
  }

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    removed[u] = true;

    for (auto e : g[u]) {
      int v = e.to;
      deg[v]--;

      if (deg[v] == 1) {
        q.push(v);
      }
    }
  }

  vector<bool> onCycle(n + 1, false);

  for (int i = 1; i <= n; i++) {
    onCycle[i] = !removed[i];
  }

  // 2. 按顺序提取环
  vector<int> cycle;

  int start = 0;
  for (int i = 1; i <= n; i++) {
    if (onCycle[i]) {
      start = i;
      break;
    }
  }

  int pre = 0, cur = start;

  do {
    cycle.push_back(cur);

    int nxt = 0;

    for (auto e : g[cur]) {
      if (onCycle[e.to] && e.to != pre) {
        nxt = e.to;
        break;
      }
    }

    pre = cur;
    cur = nxt;

  } while (cur != start);

  // 3. 多源 BFS，求每个点对应的环上根节点
  vector<int> parent(n + 1, 0);
  vector<int> root(n + 1, 0);

  queue<int> bfs;

  for (int u : cycle) {
    root[u] = u;
    parent[u] = u;
    bfs.push(u);
  }

  while (!bfs.empty()) {
    int u = bfs.front();
    bfs.pop();

    for (auto e : g[u]) {
      int v = e.to;

      if (root[v] != 0)
        continue;

      root[v] = root[u];
      parent[v] = u;
      bfs.push(v);
    }
  }

  int a = root[x];
  int b = root[y];

  // 4. 判断是否有解
  if (a == b) {
    cout << -1 << '\n';
    return 0;
  }

  // 5. 保存每条边的方向
  vector<int> from(n), to(n);
  vector<bool> assigned(n, false);

  // x -> a：树枝方向从 x 指向环
  for (int u = x; u != a; u = parent[u]) {
    int p = parent[u];

    for (auto e : g[u]) {
      if (e.to == p) {
        from[e.id] = u;
        to[e.id] = p;
        assigned[e.id] = true;
        break;
      }
    }
  }

  // b -> y：树枝方向从环指向 y
  for (int u = y; u != b; u = parent[u]) {
    int p = parent[u];

    for (auto e : g[u]) {
      if (e.to == p) {
        from[e.id] = p;
        to[e.id] = u;
        assigned[e.id] = true;
        break;
      }
    }
  }

  // 6. 环上节点下标
  int k = (int)cycle.size();

  vector<int> pos(n + 1);

  for (int i = 0; i < k; i++) {
    pos[cycle[i]] = i;
  }

  int ia = pos[a];
  int ib = pos[b];

  // 7. 环的顺时针方向：a -> b
  int i = ia;

  while (i != ib) {
    int j = (i + 1) % k;

    int u = cycle[i];
    int v = cycle[j];

    for (auto e : g[u]) {
      if (e.to == v) {
        from[e.id] = u;
        to[e.id] = v;
        assigned[e.id] = true;
        break;
      }
    }

    i = j;
  }

  // 8. 环的逆时针方向：a -> b
  i = ia;

  while (i != ib) {
    int j = (i - 1 + k) % k;

    int u = cycle[i];
    int v = cycle[j];

    for (auto e : g[u]) {
      if (e.to == v) {
        from[e.id] = u;
        to[e.id] = v;
        assigned[e.id] = true;
        break;
      }
    }

    i = j;
  }

  // 9. 其他边任意定向
  for (int i = 0; i < n; i++) {
    if (!assigned[i]) {
      from[i] = U[i];
      to[i] = V[i];
    }

    cout << from[i] << ' ' << to[i] << '\n';
  }

  return 0;
}
