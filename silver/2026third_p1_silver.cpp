#include <bits/stdc++.h>
#define ll long long
#define P pair<ll, ll>
using namespace std;

signed main(){
  ll n,h;
  cin >> n >> h;
  vector<P> a(n);
  for (ll i = 0; i < n; i++){
    cin >> a[i].second;
  }

  ll k;
  cin >> k;
  for (ll i = 0; i < k; i++){
    ll t;
    cin >> t;
    t--;
    a[t].first = -1;
  }

  priority_queue<P, vector<P>, greater<P>> pq;

  for (ll i = 0; i < h-1; i++) pq.push(a[i]);
  vector<ll> cycle;
  ll cycleLen = 0;
  for (ll i = 0; i <= n-h; i++){
    pq.push(a[i+h-1]);
    cycleLen += pq.top().second;
    if (pq.top().first == -1) cycle.push_back(cycleLen);
    pq.pop();
  }

  ll q;
  cin >> q;
  while (q--){
    ll t;
    cin >> t;
    ll ans = t/cycleLen * cycle.size(); // repeats of cycle
    ans += upper_bound(cycle.begin(), cycle.end(), t%cycleLen) - cycle.begin(); // extras

    cout << ans << '\n';
  }
}
