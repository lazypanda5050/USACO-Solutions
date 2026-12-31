#include <bits/stdc++.h>
using namespace std;

int n,m,barnsVisited=0,barnsClosed=0;
vector<bool> visited;
vector<bool> closed;
vector<vector<int>> adj;

void floodfill(int cur){
    if (visited[cur] || closed[cur]) return;
    //cout << "visiting " << cur << endl;
    
    visited[cur] = true;
    barnsVisited++;
    
    for (int barn : adj[cur]){
        floodfill(barn);
    }
}

void solve(int start){
    floodfill(start);
    
    if (barnsVisited == n-barnsClosed){
        cout << "YES\n";
    }
    else{
        cout << "NO\n";
    }
}

signed main(){
    freopen("closing.in", "r", stdin);
    freopen("closing.out", "w", stdout);
    cin >> n >> m;
    visited.resize(n, false);
    closed.resize(n, false);
    adj.resize(n);
    for (int i = 0; i < m; i++){
        int a,b;
        cin >> a >> b;
        a--,b--;
        adj[a].emplace_back(b);
        adj[b].emplace_back(a);
    }
    
    vector<int> closing(n);
    for (int i = 0; i < n; i++){
        cin >> closing[i];
        closing[i]--;
    }
    
    solve(closing[n-1]);
    
    for (int i = 0; i < n-1; i++){
        barnsVisited=0;
        fill(visited.begin(), visited.end(), false);
        barnsClosed++;
        closed[closing[i]] = true;
        //cout << "closed " << closing[i] << endl;
        solve(closing[n-1]);
    }
}