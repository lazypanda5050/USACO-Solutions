#include <bits/stdc++.h>
using namespace std;

struct Log{
  int day, cow, change;
};

signed main(){
  freopen("measurement.in", "r", stdin);
  freopen("measurement.out", "w", stdout);
  int n,g;
  cin >> n >> g;
  vector<Log> log(n);
  map<int, int> cows;
  for (auto& l : log){
    cin >> l.day >> l.cow >> l.change;
    cows[l.cow] = g;
  }

  sort(log.begin(), log.end(), [](const Log& a, const Log& b){
      return a.day < b.day;
    });

  map<int, int> prod{{g,n}};

  int ans = 0;
  for (Log l : log){
    int milk = cows[l.cow];
    bool wasTop = milk == prod.rbegin()->first;
    int prevCount = prod[milk];

    prod[milk]--;
    if (prod[milk] == 0) prod.erase(milk);

    milk += l.change;
    cows[l.cow] = milk;
    prod[milk]++;

    bool isTop = milk == prod.rbegin()->first;
    int cur = prod[milk];

    if (wasTop){
      if (isTop && cur == prevCount) continue;

      ans++;
    }
    else if (isTop){
      ans++;
    }
  }

  cout << ans << '\n';
}
