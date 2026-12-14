// https://atcoder.jp/contests/abc487/tasks/abc487_c
/*
思路选择
----------------------------------------
求最小步数（最少格子数）→ BFS 最适合，BFS 第一次抵达终点就是答案。

状态设计
----------------------------------------
dist[i][j][type]
    type = 0：当前走到 (i,j)，下一格是偶数位，要求：A_next < A[i][j]
    type = 1：当前走到 (i,j)，下一格是奇数位，要求：A_next > A[i][j]
值含义：到达该状态的最少格子数量。

起点状态：
位置 (0,0)，步数 = 1，下一步是第 2 格 → type = 0。

状态转移
----------------------------------------
取出队列状态 (x,y,t)，当前步数 step。
遍历四个方向 (nx, ny)：
    t == 0：要求 A[nx][ny] < A[x][y]，满足则新状态 nt = 1
    t == 1：要求 A[nx][ny] > A[x][y]，满足则新状态 nt = 0
如果 dist[nx][ny][nt] 还没被访问（INF）：
    dist[nx][ny][nt] = step + 1
    入队

终止条件
----------------------------------------
只要弹出的状态坐标是右下角 (N-1,N-1)，直接输出 step，结束程序。
队列走完都没触发终点 → 输出 -1。
*/
// https://atcoder.jp/contests/abc487/tasks/abc487_c
#include <iostream>
#include <queue>
#include <vector>
using namespace std;
using ll = long long;
using p = pair<int, int>;
const int inf = 1e9;
int dx[] = {1, -1, 0, 0};
int dy[] = {0, 0, -1, 1};

int main() {
  int n;
  cin >> n;
  vector<vector<int>> a(n, vector<int>(n));
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      cin >> a[i][j];
    }
  }
  // dist[i][j][0]:到(i,j)，下一步要更小；[1]:下一步要更大
  vector<vector<vector<int>>> dist(n,
                                   vector<vector<int>>(n, vector<int>(2, inf)));
  queue<pair<p, int>> q;
  dist[0][0][0] = 1;
  q.push({{0, 0}, 0});

  while (!q.empty()) {
    auto [pos, t] = q.front();
    q.pop();
    auto [x, y] = pos;
    int step = dist[x][y][t];

    if (x == n - 1 && y == n - 1) {
      cout << step << '\n';
      return 0;
    }
    for (int dir = 0; dir < 4; ++dir) {
      int nx = x + dx[dir];
      int ny = y + dy[dir];
      if (nx < 0 || nx >= n || ny < 0 || ny >= n)
        continue;
      bool ok = false;
      if (t == 0) {
        if (a[nx][ny] < a[x][y])
          ok = true;
      } else {
        if (a[nx][ny] > a[x][y])
          ok = true;
      }
      if (!ok)
        continue;
      int nt = 1 - t;
      if (dist[nx][ny][nt] == inf) {
        dist[nx][ny][nt] = step + 1;
        q.push({{nx, ny}, nt});
      }
    }
  }
  cout << -1 << '\n';
  return 0;
}
