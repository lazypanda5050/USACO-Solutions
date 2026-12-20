#include <bits/stdc++.h>
using namespace std;

signed main(){
  freopen("homework.in", "r", stdin);
  freopen("homework.out", "w", stdout);
  int n;
  cin >> n;
  vector<int> q(n+1);
  for (int i = 0; i < n; i++) cin >> q[i];
  q[n] = INT_MAX;

  vector<int> sfxSum(n+1), sfxMin(n+1);
  sfxSum[n] = 0;
  sfxMin[n] = n;

  for (int i = n-1; i >= 0; i--){
    sfxSum[i] = sfxSum[i+1]+q[i];
    if (q[i] < q[sfxMin[i+1]]){
      sfxMin[i] = i;
    }
    else{
      sfxMin[i] = sfxMin[i+1];
    }
  }

  // for (int i = 0; i <= n; i++) cout << sfxSum[i] << ' ' << sfxMin[i] << endl;

  vector<int> ans;
  int bestSum = -1;
  int bestCount = 1;

  for (int k = 1; k <= n-2; k++){ //k = 2, sfxMin[k] = 3 [2]
    long long curSum = sfxSum[k] - q[sfxMin[k]];
    long long curCount = n - k - 1;

    if (curSum * bestCount > bestSum * curCount) {
      bestSum = curSum;
      bestCount = curCount;
      ans.clear();
      ans.push_back(k);
    }
    else if (curSum * bestCount == bestSum * curCount) {
      ans.push_back(k);
    }
  }

  // cout << endl;

  int a = ans.size();
  for (int i = 0; i < a; i++){
    cout << ans[i] << '\n';
  }
}
