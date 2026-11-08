#include <bits/stdc++.h>
#define ll long long
using namespace std;

ll solve(){
  ll a,b,c,d;
  cin >> a >> b >> c >> d;
  if (a == c && b == d){
    return 0;
  }

  ll ans = 0;
  while (a != c || b != d){
    if (c < a || d < b){
      return -1;
    }

    if (c > d){
      ll ops = max(1LL,(c-a)/d);
      c -= ops*d;
      ans += ops;
    }
    else if (c < d){
      ll ops = max(1LL,(d-b)/c);
      d-=ops*c;
      ans += ops;
    }
    else{
      return -1;
    }
  }
  return ans;
}

signed main(){
  ll T;
  cin >> T;
  while (T--){
    cout << solve() << '\n';
  }
}
