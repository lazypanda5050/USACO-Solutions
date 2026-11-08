#include <bits/stdc++.h>
using namespace std;

int main(){
  cin.tie(0)->sync_with_stdio(false);
  int n;
  cin >> n;

  vector<int> p(n+1);
  vector<int> children(n+1, 0);
  vector<int> length(n+1, 0);
  int bankLength = 1;

  for (int i = 1; i <= n; i++){
    cin >> p[i];

    children[p[i]]++;
    length[i] = length[p[i]]+1;

    if (children[p[i]] == 1){
      bankLength--;
    }

    bankLength++;
  }

  int query;
  for (int i = 0; i < bankLength; i++){
    cin >> query;

    if (i == bankLength-1){ // last one
      cout << 0 << '\n';
      return 0;
    }

    int ans = length[query];
    int curParent = p[query];
    while (children[curParent] == 1){
      if (ans == 0){
        break;
      }
      ans--;
      curParent = p[curParent];
    }

    // mark query word as read
    int curr = p[query];
    while (curr != 0) {
      children[curr]--;
      if (children[curr] > 0) break;
      curr = p[curr];
    }

    cout << ans << '\n';

  }
}
