#include <bits/stdc++.h>
using namespace std;

int main(){
  freopen("div7.in", "r", stdin);
  freopen("div7.out", "w", stdout);
  int n;
  cin >> n;
  vector<int> first(7, -1);
  first[0] = 0;

  int a, sum=0, ans = -1;
  for (int i = 0; i < n; i++){
    cin >> a;
    sum += a;
    sum %= 7;

    if (first[sum] == -1){
      first[sum] = i;
    }
    else{
      ans = max(ans, i-first[sum]);
    }
  }

  cout << ans << '\n';
}
