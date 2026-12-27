// https://leetcode.cn/problems/rectangle-overlap/
#include <vector>
using namespace std;
class Solution {
public:
  bool is(int l1, int r1, int l2, int r2) { return max(l1, l2) < min(r1, r2); }
  bool isRectangleOverlap(vector<int> &rec1, vector<int> &rec2) {
    return is(rec1[0], rec1[2], rec2[0], rec2[2]) &&
           is(rec1[1], rec1[3], rec2[1], rec2[3]);
  }
};