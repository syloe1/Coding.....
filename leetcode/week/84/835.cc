// https://leetcode.cn/problems/image-overlap/description/
#include <cmath>
#include <vector>

using namespace std;
class Solution {
public:
  int largestOverlap(vector<vector<int>> &img1, vector<vector<int>> &img2) {
    int n = img1.size();
    int ans = 0;
    // 枚举区间是从 [-(n-1) ~ (n-1)]
    for (int dx = -(n - 1); dx < n; dx++) {
      for (int dy = -(n - 1); dy < n; dy++) {
        int cnt = 0;
        // 遍历 img1
        for (int i = 0; i < n; i++) {
          for (int j = 0; j < n; j++) {

            int x = i + dx;
            int y = j + dy;

            // 检查边界
            if (x < 0 || x >= n || y < 0 || y >= n)
              continue;

            // 判断是否重叠
            if (img1[i][j] == 1 && img2[x][y] == 1) {
              cnt++;
            }
          }
        }

        ans = max(ans, cnt);
      }
    }
    return ans;
  }
};