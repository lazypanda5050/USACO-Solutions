#include <bits/stdc++.h>
#define P pair<int,int>
using namespace std;

signed main(){
    freopen("helpcross.in", "r", stdin);
    freopen("helpcross.out", "w", stdout);
    int c,n; cin >> c >> n;
    multiset<int> chickens;
    for (int i = 0; i < c; i++){
        int a;
        cin >> a;
        chickens.insert(a);
    }
    
    vector<P> cows(n);
    for (int i = 0; i < n; i++){
        cin >> cows[i].second >> cows[i].first;
    }
    
    sort(cows.begin(), cows.end());
    
    int ans = 0;
    for (P cow : cows){
        auto choice = chickens.lower_bound(cow.second);
        if (choice != chickens.end() && *choice <= cow.first){
            ans++;
            chickens.erase(choice);
        }
    }
    
    cout << ans << '\n';
}