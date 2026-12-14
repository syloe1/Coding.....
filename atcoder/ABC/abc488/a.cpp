#include <iostream>
#include <string>
using namespace std;
int main() {
  string s, t, u;
  cin >> s >> t >> u;
  bool ok1 = (u[0] == s[0] || u[0] == s[1]);
  bool ok2 = (u[1] == t[0] || u[1] == t[1]);
  if (ok1 && ok2)
    cout << "Yes\n";
  else
    cout << "No\n";
  return 0;
}