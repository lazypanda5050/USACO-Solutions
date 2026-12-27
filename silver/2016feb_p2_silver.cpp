#include "bits/stdc++.h"
using namespace std;

signed main(){
    freopen("balancing.in", "r", stdin);
    freopen("balancing.out", "w", stdout);
    int n;
    vector<pair<int, int>> x,y;
    cin >> n;
    for(int i = 0; i < n; i++){
        int a, b;
        cin >> a >> b; 
        x.push_back({a,b});
        y.push_back({b,a});
    }
    sort(x.begin(), x.end());
    sort(y.begin(), y.end());
    int ans = INT_MAX;
    for(int i = 0; i < n; i++){
        int sum1 = i, sum2 = n-i;
        int q1 = 0, q2 = 0;
        for(int j = 0; j < n; j++){
            if(y[j].second < x[i].first){
              // point crosses over to other side
              sum1--;
              q1++;
            }
            else{
              // point comes over to this side
              sum2--;
              q2++;
            }
            ans = min(ans, max(sum1, max(sum2, max(q1, q2))));
        }
    }
    cout << ans << endl;
}
