#include <bits/stdc++.h>
#define Cow array<int,3>
using namespace std;

signed main(){
    freopen("convention2.in", "r", stdin);
    freopen("convention2.out", "w", stdout);
    int n;
    cin >> n;
    vector<Cow> cows;
    for (int i = 0; i < n; i++){
        int a,t;
        cin >> a >> t;
        cows.push_back({-i,a,t});
    }
    
    sort(cows.begin(), cows.end(), [](const Cow& a, const Cow& b){
       return a[1]<b[1]; 
    });
    
    int curCow = 0;
    int curTime = 0;
    int ans = 0;
    
    priority_queue<Cow> pq;
    
    while (curCow < n || !pq.empty()) {
        if (pq.empty() && curTime < cows[curCow][1]) {
            // no waiting cows, jump to the next cow that arrives
            curTime = cows[curCow][1];
        }

        while (curCow < n && cows[curCow][1] <= curTime) {
            // add other cows that arrived
            pq.push(cows[curCow]);
            curCow++;
        }

        Cow cow = pq.top(); // next cow to eat
        pq.pop();

        ans = max(ans, curTime - cow[1]);
        curTime += cow[2];
    }

    cout << ans << '\n';
}