#include <bits/stdc++.h>
#define ll long long
#define P pair<ll, ll>
using namespace std;

signed main(){
    freopen("reststops.in", "r", stdin);
    freopen("reststops.out", "w", stdout);
    ll l,n,rf,rb;
    cin >> l >> n >> rf >> rb;
    vector<P> stops(n);
    
    for (ll i = 0; i < n; i++) cin >> stops[i].first >> stops[i].second;
    
    
    ll curMax = 0;
    vector<P> chosen;
    for (ll i = n-1; i >= 0; i--){
        curMax = max(curMax, stops[i].second);
        if (curMax == stops[i].second) chosen.push_back(stops[i]);
    }
    
    reverse(chosen.begin(), chosen.end()); // the stops to rest at
    
    ll ans = 0;
    ll cur = 0;
    
    for (const auto& [pos, val] : chosen){
        long long gap = (pos - cur)*(rf-rb);
        ans += gap*val;
        cur = pos;
    }
    
    cout << ans << '\n';
}