// https://ac.nowcoder.com/acm/contest/145255/D

#include <iostream>
using namespace std;

using ll = long long;

const ll MOD = 1e9 + 7;
const int N = 2e5 + 10;

ll qpow(ll a, ll b) {
  ll res = 1;
  while (b) {
    if (b & 1)
      res = res * a % MOD;
    a = a * a % MOD;
    b >>= 1;
  }
  return res;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  string s, t;
  cin >> n >> s >> t;

  int diff = 0;
  int cnt = 0;

  for (int i = 0; i < n - 1; i++) {
    if (s[i] == '1')
      diff++;
    if (t[i] == '1')
      diff--;

    if (diff == 0) {
      cnt++;
    }
  }

  ll total = qpow(2, n - 1);
  ll good = qpow(2, cnt);

  cout << (total - good + MOD) % MOD << '\n';

  return 0;
}
