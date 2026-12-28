// https://leetcode.cn/problems/keys-and-rooms/description/
#include <vector>
using namespace std;

class Solution {
public:
  // 标记后 不会重复访问
  vector<bool> vs;
  void dfs(vector<vector<int>> &rooms, int cur) {
    vs[cur] = true;
    for (int key : rooms[cur]) {
      if (!vs[key]) {
        dfs(rooms, key);
      }
    }
  }
  bool canVisitAllRooms(vector<vector<int>> &rooms) {
    int n = rooms.size();
    vs.assign(n, false);
    dfs(rooms, 0);
    for (int i = 0; i < n; i++) {
      if (!vs[i]) {
        return false;
      }
    }
    return true;
  }
};