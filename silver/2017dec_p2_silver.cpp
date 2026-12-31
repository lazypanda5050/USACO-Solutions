#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct Log{
    ll day, cow, change;
};

signed main(){
    freopen("measurement.in", "r", stdin);
    freopen("measurement.out", "w", stdout);
    ll n,g;
    cin >> n >> g;
    
    vector<Log> log;
    unordered_map<ll, ll> cows;
    for (ll i = 0; i < n; i++){
        ll a,b,c;
        cin >> a >> b >> c;
        log.push_back({a,b,c});
        cows[log[i].cow] = g;
    }
    
    sort(log.begin(), log.end(), [](Log& a, Log& b){
       return a.day < b.day; 
    });
    
    map<ll, ll> production; // {amount, cows that produce amount}
    production[g] = n;
    
    ll ans = 0;
    for (Log l : log){
        ll amt = cows[l.cow];
        ll count = production[amt];
        bool wasTop = (amt == production.rbegin()->first);

        production[amt]--;
        if (production[amt] == 0) production.erase(amt);

        ll newAmt = amt+l.change;
        cows[l.cow] = newAmt;
        production[newAmt]++;
        bool isTop = (newAmt == production.rbegin()->first);
        ll newCount = production[newAmt];
        
        if (wasTop != isTop || (wasTop && isTop && newCount != count)) ans++;
    }
    
    cout << ans << '\n';
}