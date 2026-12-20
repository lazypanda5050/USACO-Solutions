#include <bits/stdc++.h>
#define ll long long
using namespace std;

signed main(){
  ll T;
  cin >> T;
  while (T--){
    ll n, m;
    cin >> n >> m;

    vector<ll> l(n), r(n);
    for (ll i = 0; i < n; i++) cin >> l[i];
    for (ll i = 0; i < n; i++) cin >> r[i];

    vector<vector<pair<ll, ll>>> adj(n);
    while (m--) {
      ll i, j, x;
      cin >> i >> j >> x;
      i--, j--;
      adj[i].push_back({j, x});
      adj[j].push_back({i, x});
    }

    bool imp = false;

    vector<bool> done(n);
    vector<pair<ll, ll>> set_v(n);
    ll ans = 0;

    for (ll i = 0; i < n; i++)
      if (!done[i]) {
        bool has_set = false;
        ll set_x;
        vector<pair<ll, ll>> mod;

        auto dfs = [&](auto self, ll i, pair<ll, ll> v) -> void{
          if (done[i]) {
            if (set_v[i].first == v.first) {
              if (set_v[i].second != v.second) imp = true;
            }
            else {
              ll x = set_v[i].first * set_v[i].second + v.first * v.second;
              x *= -1;
              if (x & 1) imp = true;
              else {
                x /= 2;
                if (!has_set){
                  has_set = true;
                  set_x = x;
                }
                else if (x != set_x) imp = true;
              }
            }
          }
          else {
            if (v.first == 1) {
              mod.push_back({l[i] - v.second, 1});
              mod.push_back({1 + r[i] - v.second, -1});
            }
            else {
              mod.push_back({v.second - r[i], 1});
              mod.push_back({1 + v.second - l[i], -1});
            }
            done[i] = true;
            set_v[i] = v;
            for (auto [j, x] : adj[i]){
              self(self, j, {-v.first, x - v.second});
            }
          }
        };
        dfs(dfs, i, {1, 0});

        if (has_set) {
          for (auto [x, y] : mod)
            if (x <= set_x) ans += y;
        } else {
          sort(mod.begin(), mod.end());
          ll cur = 0, opt = 0;
          for (auto [x, y] : mod) opt = max(opt, cur += y);
          ans += opt;
        }
      }
    if (imp) {
      cout << -1 << '\n';
    } else {
      cout << ans << '\n';
    }
  }
}
