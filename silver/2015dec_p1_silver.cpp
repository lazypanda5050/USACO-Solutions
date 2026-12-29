#include <bits/stdc++.h>
#define P pair<int,int>
using namespace std;

int n,m,ans=0;
vector<vector<bool>> visited;
vector<vector<bool>> lit;
vector<vector<vector<P>>> switches;

void floodfill(int x, int y){
    //cout << "visiting " << x+1 << ' ' << y+1 << endl;
    
    if (x < 0 || x >= n || y < 0 || y >= n) return;
    if (visited[x][y] || !lit[x][y]) return;
    //cout << x+1 << ' ' << y+1 << " passed checks" << endl;
    
    visited[x][y] = true;
    
    for (auto& [r,c] : switches[x][y]){
        if (!lit[r][c]) {
            ans++;
            //cout << "toggled " << r+1 << ' ' << c+1 << " from " << x+1 << ' ' << y+1 << endl;
        }
        
        lit[r][c] = true;

        
        // after lighting a switch, visit the room if adjacent to a visited room
        if ((r<n-1&&visited[r+1][c]) ||
            (c<n-1&&visited[r][c+1]) ||
            (r>0  &&visited[r-1][c]) ||
            (c>0  &&visited[r][c-1])){
                // is adjacent
                floodfill(r,c);
            }
    }
    
    //cout << "visiting adjacent from " << x+1 << ' ' << y+1 << endl;
    
    floodfill(x-1,y); // 0 0 - already visited, return
    floodfill(x+1,y); // 2 0 - out of bounds, 2 > n
    floodfill(x,y-1); // 1 -1 - out of bounds, -1 < 0
    floodfill(x,y+1); // 1 1
}

signed main() {
    freopen("lightson.in", "r", stdin);
    freopen("lightson.out", "w", stdout);
	cin >> n >> m;
	if (n == 1){
	    cout << 1 << endl;
	    return 0;
	}
	visited.resize(n, vector<bool>(n, false));
	lit.resize(n, vector<bool>(n, false));
	switches.resize(n, vector<vector<P>>(n));
	lit[0][0] = true;

	for (int i = 0; i < m; i++) {
		int a,b,c,d;
		cin >> a >> b >> c >> d;
		a--,b--,c--,d--;
		switches[a][b].push_back({c,d});
	}
	
	floodfill(0,0);
	
	cout << ans+1 << '\n';
	
}