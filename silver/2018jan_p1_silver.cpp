#include <bits/stdc++.h>
using namespace std;

struct Event{
  int t;
  bool start; // true if start false if end
  int id;
};

int main(){
  freopen("lifeguards.in", "r", stdin);
  freopen("lifeguards.out", "w", stdout);
  int n;
  cin >> n;
  int a,b;
  vector<Event> events;
  for (int i = 0; i < n; i++){
    cin >> a >> b;
    events.push_back({a,true,i});
    events.push_back({b,false,i});
  }

  sort(events.begin(), events.end(), [](const Event& a, const Event& b){
    if (a.t == b.t) return a.start > b.start;
    return a.t < b.t;
      });

  vector<int> alone(n, 0);

  set<int> active;
  int prevTime = 0;
  int totalTime = 0;

  for (Event& e : events){
    int curTime = e.t;

    if (active.size() > 0){
      totalTime += curTime-prevTime;
    }

    if (active.size() == 1){
      alone[*active.begin()] += curTime-prevTime;
    }

    if (e.start){
      active.insert(e.id);
    }
    else{
      active.erase(e.id);
    }
    prevTime = curTime;
  }

  int ans = *min_element(alone.begin(), alone.end());

  cout << totalTime-ans << '\n';
}
