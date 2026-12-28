// https://leetcode.cn/problems/split-array-into-fibonacci-sequence/description/
#include <string>
#include <vector>
using namespace std;
/*
不是划分型dp
划分dp , dp[i] 前i个字符满足某种划分条件  dp[i][j]某个区间是否满足条件
枚举最后一段， 从之前的状态转移过来
f[i] + f[i+1] = f[i+2]
当前能不呢划分出下一段， 取决于前面两个数字
我们需要不断尝试前两个数字的长度，然后根据它们的和确定后面的数字。
这更适合用回溯。
*/
using ll = long long;
class Solution {
public:
  vector<int> path; // 保存已经拆分出来的数字
  /*
        每次从字符串当前位置 start 开始，尝试截取一个数字。
        0开头不戒断  数字不能有前导零
        数字超过INT_MAX
        判断斐波那契关系
    */
  bool bc(string &num, int st) {
    if (st == num.size()) {
      return path.size() >= 3;
    }
    ll cur = 0;
    for (int i = st; i < num.size(); i++) {
      if (num[st] == '0' && i > st) {
        break;
      }
      cur = cur * 10 + (num[i] - '0');
      if (cur >= (1LL << 31)) {
        break;
      }
      if (path.size() >= 2) {
        ll s = (ll)path[path.size() - 1] + path[path.size() - 2];
        if (cur < s) {
          continue;
        }
        if (cur > s)
          break;
      }
      // 压入
      path.push_back(int(cur));
      // handle
      if (bc(num, i + 1)) {
        return true;
      }
      // pop
      path.pop_back();
    }
    return false;
  }
  vector<int> splitIntoFibonacci(string num) {
    path.clear();
    bc(num, 0);
    return path.size() >= 3 ? path : vector<int>{};
  }
};