#include <bits/stdc++.h>
#define P pair<int, int>
using namespace std;

class DSU {
private:
	vector<int> parent;

public:
  int groups;
	DSU(int n) {
		parent.resize(n);
		for (int i = 0; i < n; i++) {
			parent[i] = i;
		}
    groups=n;
	}

	int find(int x) {
		if (parent[x] == x) {
			return x;
		}
		return parent[x] = find(parent[x]);
	}

	int unite(int x, int y) {
		int xP = find(x);
		int yP = find(y);
		if (xP != yP) {
			parent[yP] = xP;
      groups--;
		}

    return find(yP);
	}
};

signed main(){
  freopen("moop.in", "r", stdin);
  freopen("moop.out", "w", stdout);
  int n;
  cin >> n;
  // if 2 particles can interact they are part of the same group, ans is # of groups
  vector<P> particles(n);
  /*
   * -1 0
   * 0 -1
   * 0 1
   * 1 0
   */

  for (int i = 0; i < n; i++){
    cin >> particles[i].first >> particles[i].second;
  }

  sort(particles.begin(), particles.end());
  // particles[i] is in the same group as particles[j] if particles[i].second <= particles[j].second

  vector<int> minimum(n, INT_MAX); // minimum value in the group that n belongs to
  DSU dsu(n);
 
  priority_queue<P, vector<P>, greater<P>> pq;
  for (int i = 0; i < n; i++){
    int val = particles[i].second; // -1
    int curMin = val; // -1
    int curRoot = i; // 1
    while (!pq.empty() && pq.top().first <= val){
      auto [newMin, node] = pq.top();
      pq.pop();

      int root = dsu.find(node);
      curMin = min(curMin, minimum[root]);
      curRoot = dsu.unite(curRoot, node);
    }

    minimum[curRoot] = min(minimum[curRoot], curMin); // 0
    pq.push({minimum[curRoot], curRoot}); // 0
    // cout << minimum[curRoot] << ' ' << curRoot << endl;
  }

  cout << dsu.groups << '\n';
}
