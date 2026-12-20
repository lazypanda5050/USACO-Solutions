#include <bits/stdc++.h>
using namespace std;

signed main(){
  freopen("helpcross.in", "r", stdin);
  freopen("helpcross.out", "w", stdout);
  multiset<int> chickens;
  vector<pair<int, int>> cows;

  int c,n, ans=0;
  cin >> c >> n;
  int a,b;
  for (int i = 0; i < c; i++){
    cin >> a;
    chickens.insert(a);
  }

  for (int i = 0; i < n; i++){
    cin >> a >> b;
    cows.push_back({b,a});
  }

  sort(cows.begin(), cows.end());

  for (int i = 0; i < n; i++){
    auto which = chickens.lower_bound(cows[i].second);
    if (which != chickens.end() && *which <= cows[i].first){
      ans++;
      chickens.erase(which);
    }
  }

  cout << ans << '\n';
}
