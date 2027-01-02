#include <bits/stdc++.h>
#define ll long long
#define P pair<ll,ll>
using namespace std;

vector<P> manure;

ll check(ll y){
  ll ans = 0;
  for (P i : manure){
    ll a = i.first, b = i.second, x = 0;
    ans += min(abs(b-a), abs(a-x)+abs(b-y));
  }

  return ans;
}

signed main(){
  freopen("teleport.in", "r", stdin);
  freopen("teleport.out", "w", stdout);
  ll n; cin >> n;
  ll a,b;
  ll minVal = LLONG_MAX, maxVal = LLONG_MIN;
  for (ll i = 0; i < n; i++){
    cin >> a >> b;
    manure.push_back({a,b});
    minVal = min(minVal, min(a,b));
    maxVal = max(maxVal, max(a,b));
  }

  ll l = minVal;
  ll r = maxVal;

  while (r-l > 3){
    ll mid1 = l+(r-l)/3;
    ll mid2 = r-(r-l)/3;
    ll res1 = check(mid1);
    ll res2 = check(mid2);

    if (res1 <= res2) r = mid2;
    if (res1 >= res2) l = mid1;
  }

  ll ans = LLONG_MAX;
  for (ll i = l; i <= r; i++){
    ans = min(ans, check(i));
  }

  cout << ans << '\n';
}
