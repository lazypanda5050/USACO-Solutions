#include <bits/stdc++.h>
#define ll long long
using namespace std;

signed main(){
  int n,k;
  cin >> n >> k;
  vector<ll> t(n);
  for (int i = 0; i < n; i++){
    cin >> t[i];
  }

  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
  for (int i = 0; i < k; i++){
    pq.push({t[i],i}); // {time, farmer id}
  }
  int cur = k;
  pair<ll, int> last;
  vector<vector<int>> events;
  while (true){
    vector<pair<ll, int>> ev;
    do {
      ev.push_back(pq.top()); // pop all the cows that finish at the same time
      pq.pop();
    } while (!pq.empty() && pq.top().first == ev[0].first);

    if (ev.size() > 1){
      // more than one cow
      vector<int> f;
      for (pair<ll, int> e : ev){
        f.push_back(e.second);
      }

      events.push_back(f);
    }

    if (cur + ev.size() > n){
      last = ev[0];
      break;
    }

    for (pair<ll, int> e : ev) {
      pq.push({e.first + t[cur], e.second});
      cur++;
    }
  }

  cout << last.first << '\n';

  vector<bool> canInterview(k, false);
  canInterview[last.second] = true;
  
  for (int i = events.size()-1; i >= 0; i--){
    bool intersect = false;
    for (int f : events[i]){
      if (canInterview[f]){
        intersect = true;
        break;
      }
    }

    if (intersect){
      for (int f : events[i]){
        canInterview[f] = true;
      }
    }
  }

  for (int i = 0; i < k; i++){
    cout << canInterview[i];
  }

  cout << '\n';
}

