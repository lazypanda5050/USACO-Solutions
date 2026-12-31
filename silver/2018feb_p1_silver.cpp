#include <bits/stdc++.h>
#define P pair<int, int>
using namespace std;

signed main(){
    freopen("reststops.in", "r", stdin);
    freopen("reststops.out", "w", stdout);
    int l,n,rf,rb;
    cin >> l >> n >> rf >> rb;
    vector<P> stops(n);
    
    for (int i = 0; i < n; i++) cin >> stops[i].first >> stops[i].second;
    
    
    int curMax = 0;
    vector<P> chosen;
    for (int i = n-1; i >= 0; i--){
        curMax = max(curMax, stops[i].second);
        if (curMax == stops[i].second) chosen.push_back(stops[i]);
    }
    
    reverse(chosen.begin(), chosen.end()); // the stops to rest at
    
    int ans = 0;
    int cur = 0;
    
    for (const auto& [pos, val] : chosen){
        long long gap = (pos - cur)*(rb-rf);
        ans += gap*val;
        cur = pos;
    }
    
    cout << ans << '\n';
}