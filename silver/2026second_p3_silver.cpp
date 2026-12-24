#include <bits/stdc++.h>
using namespace std;

signed main(){
  int n; cin >> n;
  vector<int> a(n);
  for (int i = 0; i < n; i++) cin >> a[i];

  vector<int> last(n+1, -1), next(n, -1);
  vector<int> ans(n, INT_MAX);

  auto addI = [&](int l, int r){
    int s = r-l;
    ans[l] = min(ans[l], s);
    ans[r%n] = min(ans[r%n], s);
  };

  int r = 0;
  for (int i = 0; i < 2*n; i++){
    int &lst = last[a[i%n]];
    if (lst == -1){
      r = max(r, i);
    }
    else if (lst < n){
      next[lst] = i;
    }
    lst = i;
  }

  for (int i = 0; i < n; i++){
    addI(i,r);
    r = max(r, next[i]);
  }

  for (int i = 0; i < 2; i++){
    for (int j = 0; j < n; j++){
      ans[(j+1)%n] = min(ans[(j+1)%n], ans[j]+1);
    }

    for (int j = n-1; j >= 0; j--){
      ans[j] = min(ans[j], ans[(j+1)%n]+1);
    }
  }

  for (int i = 0; i < n; i++){
    if (i) cout << ' ';
    cout << ans[i];
  }
}
