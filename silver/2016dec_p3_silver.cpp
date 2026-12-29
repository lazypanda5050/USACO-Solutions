#include <bits/stdc++.h>
#define P pair<int, int>
using namespace std;

vector<P> cows;
vector<int> power;
vector<vector<int>> reachable;

int floodfill(int cur, vector<bool>& visited){
    if (visited[cur]) return 0;
    int ans = 1;
    visited[cur] = true;
    
    for (int cow : reachable[cur]){
        ans += floodfill(cow, visited);
    }
    
    return ans;
}

signed main(){
	freopen("moocast.in", "r", stdin);
	freopen("moocast.out", "w", stdout);
    int n;
    cin >> n;
    
    reachable.resize(n);

    int a,b,p;
    for (int i = 0; i < n; i++){
        cin >> a >> b >> p;
        cows.push_back({a,b});
        power.push_back(p);
    }
    
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            // determine if i can reach j
            int dist = (cows[i].first-cows[j].first)*(cows[i].first-cows[j].first) +
                    (cows[i].second-cows[j].second)*(cows[i].second-cows[j].second); // distance (squared)
            if (dist <= power[i]*power[i]){
                reachable[i].emplace_back(j);
            }
        }
    }
    
    int ans = 0;
    for (int i = 0; i < n; i++){
        vector<bool> visited(n, false);
        
        ans = max(ans, floodfill(i, visited));
    }
    
    cout << ans << '\n';
}