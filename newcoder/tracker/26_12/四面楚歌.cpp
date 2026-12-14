// https://www.nowcoder.com/practice/cea85fd3691a465baa2350f50f261cec?channelPut=tracker2
/*
当题目问「哪些点能到达目标」时，可以考虑从目标反向搜索，判断哪些点能被搜索到。
*/
#include <iostream>
#include <queue>
#include <vector>

using namespace std;
struct Point {
  int x, y;
};
int main() {
  int n, m;
  cin >> n >> m;
  vector<string> grid(n);
  for (int i = 0; i < n; i++)
    cin >> grid[i];
  vector<vector<bool>> vs(n, vector<bool>(m, false));
  int dx[] = {-1, 1, 0, 0};
  int dy[] = {0, 0, -1, 1};
  queue<Point> q;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (i != 0 && i != n - 1 && j != 0 && j != m - 1) {
        continue;
      }
      if (grid[i][j] != '1' && !vs[i][j]) {
        vs[i][j] = true;
        q.push({i, j});
      }
    }
  }
  int ans = 0;
  while (!q.empty()) {
    auto cur = q.front();
    q.pop();
    if (grid[cur.x][cur.y] == '0') {
      ans++;
    }
    for (int k = 0; k < 4; k++) {
      int nx = cur.x + dx[k];
      int ny = cur.y + dy[k];
      if (nx < 0 || nx >= n || ny < 0 || ny >= m) {
        continue;
      }
      if (vs[nx][ny] || grid[nx][ny] == '1') {
        continue;
      }
      vs[nx][ny] = true;
      q.push({nx, ny});
    }
  }
  cout << ans << "\n";
  return 0;
}