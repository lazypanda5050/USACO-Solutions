#include <bits/stdc++.h>
#define ll long long
using namespace std;

signed main(){
  ll N,C;
  cin >> N >> C;
  vector<ll> f(C);
  for (ll& a : f) cin >> a;

  vector<ll> p(N);
  for (ll& a : p){
    cin >> a;
    a--;
  }

  vector<queue<ll>> q(C); // queue[i] contains contestants who satisify criteria i
  vector<ll> invitedUnder(N,C);
  // c = not invited, -1 = declined

  for (ll i = 0; i < N; i++){
    ll n;
    cin >> n;

    for (ll j = 0; j < n; j++){
      ll c; cin >> c;
      c--;
      q[c].push(i);
    }
  }
  
  ll ans = 0;
  for (ll i = 0; i < C; i++){
    ll invited = 0;
    while (!q[i].empty() && invited < f[i]){
      ll x = q[i].front();
      q[i].pop();
      if (invitedUnder[x] < i) continue; // already invited or declined
      invitedUnder[x] = i;
      ans += x+1; // 0 index => 1 index
      invited++;
    }
  }

  for (ll d : p){
    cout << ans << '\n';
    ll c = invitedUnder[d];
    invitedUnder[d] = -1; // declined
    if (c == C) continue; // was not invited anyways

    ans -= d+1; // reverse the addition

    while (!q[c].empty()){
      // find another person
      ll x = q[c].front();
      q[c].pop();
      if (invitedUnder[x] < c) continue;
      swap(c, invitedUnder[x]);
      if (c == C){
        ans += x+1;
        break;
      }
    }
  }
}
