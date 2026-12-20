#include <bits/stdc++.h>
using namespace std;

signed main(){
  int T,C; cin >> T >> C;
  while (T--){
    int n; cin >> n;
    string a,b; cin >> a >> b;

    vector<int> cnt[2][2];

    for (int i = 0; i < n; i++){
      cnt[a[i]=='N'][b[i]=='N'].push_back(i);
    }

    bool ans = count(a.begin(), a.end(), 'J') == count(b.begin(), b.end(), 'J') 
      && count(a.begin(), a.end(), 'N') % 2 == 0 
      && (cnt[0][0].empty() || cnt[1][1].empty() || cnt[0][1].size() || cnt[1][0].size());
    if (ans) cout << "YES" << '\n';
    else cout << "NO" << '\n';

    if (!C or !ans) continue;
    vector<int> p;
    if (cnt[0][0].size() == n or cnt[1][1].size() == n) {
      for (int i = 0; i < n; i++) p.push_back(i);
    } else {
      for (int i = 0; i < cnt[0][0].size(); i++) p.push_back(cnt[0][0][i]);

      p.push_back(cnt[0][1].back()); cnt[0][1].pop_back();

      for (int i = 0; i < cnt[1][1].size(); i++) p.push_back(cnt[1][1][i]);

      while (cnt[0][1].size() && cnt[1][0].size()) {
        p.push_back(cnt[1][0].back());
        cnt[1][0].pop_back();

        p.push_back(cnt[0][1].back());
        cnt[0][1].pop_back();
      }
      p.push_back(cnt[1][0].back());
    }
    for (int i = 0; i < n; i++) cout << p[i] + 1 << " \n"[i == n - 1];
    int l = 0;
    cout << "J";
    for (int i = 1; i < n; i++){
      if (a[p[i]] == 'N') l = 1 - l;
      cout << "JN"[l];
    }
    cout << '\n';
  }
}
