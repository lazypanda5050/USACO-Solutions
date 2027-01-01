#include <bits/stdc++.h>
#define ll long long
using namespace std;

signed main(){
  freopen("diamond.in", "r", stdin);
  freopen("diamond.out", "w", stdout);
  ll n,k;
  cin >> n >> k;
  vector<int> a(n);

  for (int i = 0; i < n; i++) cin >> a[i];
  sort(a.begin(), a.end());

  vector<ll> larger(n);
  ll r = 0;

  for (ll l = 0; l < n; l++) {
    if (r < l) r = l;
    while (r < n && a[r] - a[l] <= k) r++;
    larger[l] = r - l;
  }

  vector<ll> sfx(n+1, 0); // suffix max of the values in larger
  sfx[0] = 0;
  for (int i = n-1; i >= 0; i--){
    sfx[i] = max(sfx[i+1], larger[i]);
  }

  ll ans = 0;
  for (int i = 0; i < n; i++){
    ans = max(ans, larger[i]+sfx[i+larger[i]]);
  }

  cout << ans << '\n';
}

// k = 4
// i = 4
// 1 5 5 9 10 12 14
