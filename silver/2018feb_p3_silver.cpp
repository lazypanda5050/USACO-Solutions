/*
Let f(y) describe the total manure transportation cost, with one end of the teleporter at y
f(y) follows a pattern of decreasing as y increases up to a minimum point, then starts increasing
The graph looks something like this:
______        ______
      \      /
       \    /
        \  /
         \/

Then, we can solve for the minimum point using ternary search, giving us our answer

Time complexity: O(N log(R)), where R = max(a,b)-min(a,b) over all piles
Space complexity: O(N)
*/

#include <bits/stdc++.h>
#define ll long long
#define P pair<int,int>
using namespace std;

vector<P> manure;

ll f(int y){
  ll ans = 0;
  for (P i : manure){
    int a = i.first, b = i.second, x = 0;
    ans += min(abs(b-a), abs(a-x)+abs(b-y));
  }

  return ans;
}

signed main(){
  freopen("teleport.in", "r", stdin);
  freopen("teleport.out", "w", stdout);
  int n; cin >> n;
  int a,b;
  int minVal = INT_MAX, maxVal = INT_MIN;
  for (int i = 0; i < n; i++){
    cin >> a >> b;
    manure.push_back({a,b});
    minVal = min(minVal, min(a,b));
    maxVal = max(maxVal, max(a,b));
  }

  int l = minVal;
  int r = maxVal;

  while (r-l > 3){
    int mid1 = l+(r-l)/3;
    int mid2 = r-(r-l)/3;
    ll res1 = f(mid1);
    ll res2 = f(mid2);

    if (res1 <= res2) r = mid2;
    if (res1 >= res2) l = mid1;
  }

  ll ans = LLONG_MAX;
  for (int i = l; i <= r; i++){
    ans = min(ans, f(i));
  }

  cout << ans << '\n';
}
