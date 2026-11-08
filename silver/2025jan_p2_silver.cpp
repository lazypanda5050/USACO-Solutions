#include <bits/stdc++.h>
#define ll long long
using namespace std;

signed main(){
  ll T;
  cin >> T;
  while (T--){
    ll n,m;
    cin >> n >> m;
    vector<ll> a;
    for (ll i = 0; i < n; i++){
      ll t;
      cin >> t;
      t %= m;
      t -= m;
      a.push_back(t);
    }

    sort(a.begin(), a.end());
    for (ll i = 0; i < n; i++){
      a.push_back(a[i]+m);
    }
    for (ll i = 0; i < n; i++){
      a.push_back(a[i]+2*m);
    }

    vector<ll> pfx;
    pfx.push_back(a[0]);
    for (ll i = 1; i < 3*n; i++){
      pfx.push_back(pfx[i-1]+a[i]);
    }

    ll ans = LLONG_MAX;
    for (ll i = n; i < 2*n; i++){
      ll cost = 0;
      if (n % 2 == 0){
        cost += a[i]*(n/2-1) - (pfx[i-1]-pfx[i-n/2]);
      }
      else{
        cost += a[i]*(n/2) - (pfx[i-1]-pfx[i-n/2-1]);
      }
      cost += (pfx[i+n/2]-pfx[i]) - a[i]*(n/2);
      ans = min(ans,cost);
    }

    cout << ans << '\n';
  }
}
