#include <bits/stdc++.h>
using namespace std;

signed main(){
    freopen("shuffle.in", "r", stdin);
    freopen("shuffle.out", "w", stdout);
    int n;
    cin >> n;
    vector<int> a(n);
    vector<int> b(n,0); // number of spots that go to position i after a shuffle
    
    for (int i = 0; i < n; i++){
        cin >> a[i];
        b[--a[i]]++;
    }
    
    queue<int> q;
    int ans = n;
    
    for (int i = 0; i < n; i++){
        if (!b[i]){
            q.push(i);
            ans--;
        }
    }
    
    while (!q.empty()){
        int cur = q.front(); q.pop(); // a spot that is empty
        
        b[a[cur]]--;
        if (b[a[cur]] == 0){
            q.push(a[cur]);
            ans--;
        }
    }
    
    cout << ans << '\n';
}