// https://leetcode.cn/problems/shifting-letters/
/*
对于每个 shifts[i] = x ， 我们会将 s 中的前 i + 1 个字母移位 x 次。
*/
#include <string>
#include <vector>
using namespace std;
using ll = long long;
class Solution {
public:
  string shiftingLetters(string s, vector<int> &shifts) {
    int n = shifts.size();
    ll sum = 0;
    for (int i = n - 1; i >= 0; i--) {
      sum += shifts[i];
      ll delta = sum % 26;
      s[i] = (s[i] - 'a' + (int)delta) % 26 + 'a';
    }
    return s;
  }
};