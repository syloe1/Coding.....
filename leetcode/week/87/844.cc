// https://leetcode.cn/problems/backspace-string-compare/description/
#include <stack>
#include <string>
using namespace std;
class Solution {
public:
  string T(string s) {
    stack<char> st;
    for (char c : s) {
      if (c == '#') {
        if (!st.empty()) {
          st.pop();
        }
      } else {
        st.push(c);
      }
    }
    string res;
    while (!st.empty()) {
      res += st.top();
      st.pop();
    }
    reverse(res.begin(), res.end());
    return res;
  }

  bool backspaceCompare(string s, string t) { return T(s) == T(t); }
};