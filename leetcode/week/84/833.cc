//  https://leetcode.cn/problems/find-and-replace-in-string/
#include <algorithm>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;
class Solution {
public:
  string findReplaceString(string s, vector<int> &indices,
                           vector<string> &sources, vector<string> &targets) {
    string ans;
    unordered_map<int, int> mp;
    for (int i = 0; i < indices.size(); i++) {
      mp[indices[i]] = i;
    }
    for (int i = 0; i < s.size();) {
      if (mp.count(i)) {
        int idx = mp[i];
        if (s.compare(i, sources[idx].size(), sources[idx]) == 0) {
          ans += targets[idx];
          // 是遍历原字符串， 所以是 + source[idx].size()
          i += sources[idx].size();
          continue;
        }
      }
      ans += s[i];
      i++;
    }
    return ans;
  }
};