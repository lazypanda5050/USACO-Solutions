#include <bits/stdc++.h>
using namespace std;

int n,m,c;
vector<int> cows;

bool check(int maxWait){
    // can you assign buses such that maxWait >= maximum waiting time
    int buses = 0;
    int cur = 0;
    int earliest = 0;
    
    while (cur < n){
        if (cur == earliest) buses++;

        if (cows[cur]-cows[earliest] <= maxWait && cur-earliest+1 <= c){
            // assign the cow to this bus
            cur++;
        }
        else{
            // asign it to the next bus
            earliest = cur;
        }
    }
    
    return buses <= m;
}

signed main(){
	freopen("convention.in", "r", stdin);
	freopen("convention.out", "w", stdout);

	cin >> n >> m >> c;
	cows.resize(n);

	for (int i = 0; i < n; i++) {
        cin >> cows[i];
    }

	sort(cows.begin(), cows.end());

	int l = 0;
	int r = cows[n - 1] - cows[0];

	while (l < r) {
		int mid = l + (r - l) / 2;

		if (check(mid)) r = mid;
		else l = mid+1;
	}
	cout << l << endl;
}