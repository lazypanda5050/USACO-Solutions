#include <bits/stdc++.h>
using namespace std;

int x,y,k,m,ans=INT_MAX;
vector<vector<vector<bool>>> visited;

void floodfill(int curX, int curY, int moves){
    if (moves > k || visited[curX][curY][moves]) return;
    //cout << "cleared " << curX << ' ' << curY << ' ' << moves << endl;
    
    visited[curX][curY][moves] = true;
    ans = min(ans, abs(m-(curX+curY)));
    
    //cout << "testing fill to top" << endl;
    // fill to top
    floodfill(x,curY,moves+1); // 14, 0, 1
    floodfill(curX,y,moves+1); // 0, 50, 1
    
    //cout << "testing empty" << endl;
    // empty
    floodfill(0,curY,moves+1);
    floodfill(curX,0,moves+1);
    
    // pour
    //cout << "testing pour" << endl;
    floodfill(curX+min(curY,x-curX),curY-min(curY,x-curX),moves+1);
    floodfill(curX-min(curX,y-curY),curY+min(curX,y-curY),moves+1);
}

signed main(){
    freopen("pails.in", "r", stdin);
    freopen("pails.out", "w", stdout);
    cin >> x >> y >> k >> m;
    //cout << x << ' ' << y << ' ' << k << ' ' << m << endl;
    visited.resize(x+1,vector<vector<bool>>(y+1,vector<bool>(k+1,false)));
    floodfill(0,0,0);
    
    cout << ans << '\n';
}