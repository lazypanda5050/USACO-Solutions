#include <bits/stdc++.h>
#define ll long long
#define P pair<ll,ll>
#define INF 9000000000000000000
using namespace std;

ll n,b;
unordered_map<ll, unordered_map<ll,ll>> dp;
vector<ll> depth;
vector<P> boots;

ll solve(ll boot, ll pos){ // 1 1 gives 0, should give 1
  if (pos >= n-1) return 0;
  if (boot > b-1) return INF;
  if (dp.find(boot) != dp.end() && dp[boot].find(pos) != dp[boot].end()){
    return dp[boot][pos];
  }

  ll ans = INF;
  for (ll i = pos+1; i <= min(n-1, pos+boots[boot].second); i++){
    if (depth[i] <= boots[boot].first && depth[pos] <= boots[boot].first) ans = min(ans, solve(boot,i)); // 1 3
  }

  ans = min(ans, solve(boot+1,pos)+1);
  // cout << "ans " << boot << ' ' << pos << ' ' << ans << endl;

  return dp[boot][pos] = ans;
}

signed main(){
  freopen("snowboots.in", "r", stdin);
  freopen("snowboots.out", "w", stdout);
  cin >> n >> b;
  ll a;
  for (ll i = 0; i < n; i++){
    cin >> a;
    depth.push_back(a);
  }

  ll s,d;
  for (ll i = 0; i < b; i++){
    cin >> s >> d;
    boots.push_back({s,d});
  }

  cout << solve(0,0) << '\n';
}
