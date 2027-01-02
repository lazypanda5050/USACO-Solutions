#include <bits/stdc++.h>
using namespace std;

struct Event {
  int time;
  bool start;
  int id;
};

signed main(){
  freopen("lifeguards.in", "r", stdin);
  freopen("lifeguards.out", "w", stdout);
  int n;
  cin >> n;

  vector<Event> events;
  for (int i = 0; i < n; i++){
    int a,b;
    cin >> a >> b;
    events.push_back({a,true,i});
    events.push_back({b,false,i});
  }

  sort(events.begin(), events.end(), [](const Event& a, const Event& b){
    return a.time < b.time;
  });

  unordered_set<int> active;
  vector<int> alone(n,0);
  pair<int, int> aloneTime; // {id, start time}
  int emptyTime=events[0].time; // start of the empty time segment
  int totalTime = events[2*n-1].time-events[0].time;

  for (Event e : events){
    if (e.start){
      active.insert(e.id);
      if (active.size() == 2){
        // ended an alone segment
        alone[aloneTime.first] += e.time - aloneTime.second;
      }
      else if (active.size() == 1){
        // ended empty segment, start alone segment
        totalTime -= e.time-emptyTime;
        aloneTime = {e.id, e.time};
      }
    }
    else{
      active.erase(e.id);
      if (active.size() == 1){
        // start alone segment
        aloneTime = {*active.begin(), e.time};
      }
      else if (active.empty()){
        // start empty segment, end alone segment
        emptyTime = e.time;
        alone[aloneTime.first] += e.time-aloneTime.second;
      }
    }
  }

  int ans = INT_MAX;
  for (int i : alone){
    ans = min(ans, i);
  }

  cout << totalTime-ans << '\n';
}

