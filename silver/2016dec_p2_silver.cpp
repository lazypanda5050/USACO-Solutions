#include <bits/stdc++.h>
using namespace std;

signed main(){
    freopen("citystate.in", "r", stdin);
    freopen("citystate.out", "w", stdout);
    int n;
    cin >> n;
    
    vector<pair<string,string>> cities; // {city[0:1], state}
    string a,b;
    for (int i = 0; i < n; i++){
        cin >> a >> b;
        cities.push_back({a.substr(0,2),b});
    }
    
    int ans = 0;
    
    unordered_map<string, int> mp;
    for (auto& [city, state] : cities){
        mp[city+state]++;
        if (city != state){
            ans += mp[state+city];
        }
    }
    cout << ans << '\n';
}