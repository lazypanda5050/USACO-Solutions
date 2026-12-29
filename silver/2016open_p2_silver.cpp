#include <bits/stdc++.h>
using namespace std;

signed main(){
  freopen("diamond.in", "r", stdin);
  freopen("diamond.out", "w", stdout);
  int n,k;
  cin >> n >> k;
  vector<int> a(n);

  for (int i = 0; i < n; i++) cin >> a[i];
  sort(a.begin(), a.end());

  vector<int> larger(n);
  int l = 0, r = 0;
  while (l < n && r < n){
    if (a[r]-a[l] <= k) r++;
    else{
      larger[l] = r-l;
      l++
    }
  }

  vector<int> sfx(n+1, -1); // suffix max of the values in larger
  sfx[0] = 0;
  for (int i = n-1; i >= 0; i--){
    sfx[i] = max(sfx[i+1], larger[i]);
  }

  int ans = 0;
  for (int i = 0; i < n; i++){
    ans = max(ans, larger[i]+sfx[i+larger[i]]);
  }

  cout << ans << '\n';
}

// k = 4
// i = 4
// 1 5 5 9 10 12 14
