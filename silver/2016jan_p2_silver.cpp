#include <bits/stdc++.h>
using namespace std;

signed main(){
    freopen("div7.in", "r", stdin);
    freopen("div7.out", "w", stdout);
    int n;
    cin >> n;
    
    vector<int> first(7,-1);
    vector<int> last(7,-1);
    
    int sum = 0;
    for (int i = 0; i < n; i++){
        int a;
        cin >> a;
        sum += a;
        sum %= 7;
        
        if (first[sum] == -1) first[sum] = i;
        last[sum] = i;
    }
    
    int ans = -1;
    
    for (int i = 0; i < 7; i++){
        ans = max(ans, last[i]-first[i]);   
    }
    
    cout << ans << '\n';
}