// https://leetcode.cn/problems/maximize-distance-to-closest-person/description/
#include <string>
#include <vector>
using namespace std;
class Solution {
public:
  int maxDistToClosest(vector<int> &seats) {
    int n = seats.size();
    int prev = -1;
    int ans = 0;
    for (int i = 0; i < n; i++) {
      if (seats[i] == 1) {
        // 第一个1
        if (prev == -1) {
          ans = i;
        } else {
          // 两个有人座位之间，取中点
          ans = max(ans, (i - prev) / 2);
        }
        prev = i;
      }
    }
    // handle right edge
    ans = max(ans, n - 1 - prev);
    return ans;
  }
};