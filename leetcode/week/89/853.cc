// https://leetcode.cn/problems/car-fleet/
#include <algorithm>
#include <vector>

using namespace std;
class Solution {
public:
  // 核心思路：排序 + 贪心
  //
  // 1. 问题转化：
  //    先假设每辆车独立行驶，计算它到达终点所需的时间：
  //    time = (target - position) / speed
  //
  //    如果后车独立到达时间 <= 前车，
  //    说明后车速度足以追上前车，最终会合并成同一个车队。
  //
  //    如果后车独立到达时间 > 前车，
  //    说明后车无法追上前车，自己形成一个新车队。
  //
  int carFleet(int target, vector<int> &position, vector<int> &speed) {
    int n = position.size();
    vector<pair<int, int>> cars;
    for (int i = 0; i < n; i++) {
      cars.push_back({position[i], speed[i]});
    }
    // 从大到小排序
    sort(cars.begin(), cars.end(), greater<pair<int, int>>());
    int ans = 0;
    double prevTime = 0;
    for (auto &[pos, spd] : cars) {
      double curTime = (double)(target - pos) / spd;
      // 当前车辆无法追上前面的车队
      // 变成一个新车队
      if (curTime > prevTime) {
        ans++;
        prevTime = curTime;
      }
    }
    return ans;
  }
};