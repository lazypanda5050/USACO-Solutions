#include <bits/stdc++.h>
#define ll long long
using namespace std;

signed main(){
  ll T;
  cin >> T;
  while (T--){
    ll q,x,t;
    cin >> q >> x >> t;
    if (q == 1){
      ll cow = x;
      if (t < 2*cow) cout << cow << '\n';
      else{
        ll cur = 2*cow-1;
        t -= cur;
        ll pos = cow;

        while (t >= 0){
          if (t <= pos) {
            pos -= t;
            break;
          } else {
            cur += pos;
            t -= pos;
            pos = 0;

            cur += 1;
            t -= 1;
            pos = cur / 2;
          }
        }
        cout << pos << '\n';
      }
    }
    else{
      ll pos = x;
      while (true) {
        if (t == 0) {
          cout << pos << '\n';
          break;
        }
        if (pos < t / 2) {
          ll step = max(1LL, (t - 2 * pos) / 3);
          pos += step;
          t -= step;
        }
        else if (pos == t / 2) {
          pos = 0;
          t -= 1;
        }
        else {
          cout << pos << '\n';
          break;
        }
      }
    }
  }
}
