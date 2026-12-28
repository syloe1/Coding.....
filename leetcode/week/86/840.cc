// https://leetcode.cn/problems/magic-squares-in-grid/description/
#include <vector>
using namespace std;
class Solution {
public:
  bool check(vector<vector<int>> &grid, int i, int j) {
    bool vs[10] = {false};

    for (int x = 0; x < 3; x++) {
      for (int y = 0; y < 3; y++) {
        // 修复：第二个下标应该是 j + y
        int num = grid[i + x][j + y];

        if (num < 1 || num > 9 || vs[num]) {
          return false;
        }

        vs[num] = true;
      }
    }

    for (int x = 0; x < 3; x++) {
      int s = 0;
      for (int y = 0; y < 3; y++) {
        s += grid[i + x][j + y];
      }
      if (s != 15)
        return false;
    }

    for (int y = 0; y < 3; y++) {
      int s = 0;
      for (int x = 0; x < 3; x++) {
        s += grid[i + x][j + y];
      }
      if (s != 15)
        return false;
    }

    if (grid[i][j] + grid[i + 1][j + 1] + grid[i + 2][j + 2] != 15)
      return false;

    if (grid[i][j + 2] + grid[i + 1][j + 1] + grid[i + 2][j] != 15)
      return false;

    return true;
  }

  int numMagicSquaresInside(vector<vector<int>> &grid) {
    int m = grid.size();
    int n = grid[0].size();

    int ans = 0;
    for (int i = 0; i + 2 < m; i++) {
      for (int j = 0; j + 2 < n; j++) {
        if (check(grid, i, j)) {
          ans++;
        }
      }
    }
    return ans;
  }
};