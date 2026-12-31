#include <bits/stdc++.h>
#define P pair<int, int>
using namespace std;

signed main(){
    freopen("reduce.in", "r", stdin);
    freopen("reduce.out", "w", stdout);
    int n;
    cin >> n;

    vector<P> cows(n);
    vector<P> ax(n);
    vector<P> ay(n);

    for (int i = 0; i < n; i++){
        cin >> cows[i].first >> cows[i].second;
        ax[i].first = cows[i].first;
        ay[i].first = cows[i].second;
        ax[i].second = i;
        ay[i].second = i;
    }
    
    sort(ax.begin(), ax.end()); // 1 4 7 8 10 50
    sort(ay.begin(), ay.end()); // 1 7 8 9 12 100

    set<int> candidates; // {0, 1, 2, 3, 4, 5}
    for (int i = 0; i < n; i++){
        int x = cows[i].first;
        int y = cows[i].second;
        
        P xp = {x,i};
        P yp = {y,i};
        
        if (xp <= ax[2] || yp <= ay[2] || xp >= ax[n-3] || yp >= ay[n-3]){
            candidates.insert(i);
        }
    }
    
    // brute force candidates
    int l = candidates.size(); // 6
    int ans = INT_MAX;
    for (auto i = candidates.begin(); i != candidates.end(); i++){
        for (auto j = next(i); j != candidates.end(); j++){
            for (auto k = next(j); k != candidates.end(); k++){
                int c1 = *i;
                int c2 = *j;
                int c3 = *k;
                
                //cout << c1 << ' ' << c2 << ' ' << c3 << " has area ";
                
                int minX = INT_MAX;
                int maxX = INT_MIN;
                int minY = INT_MAX;
                int maxY = INT_MIN;
                
                for (int c = 0; c < n; c++){
                    const auto& [x,y] = cows[c];
                    
                    if (c == c1 || c == c2 || c == c3) continue;
                    
                    minX = min(minX, x);
                    maxX = max(maxX, x);
                    minY = min(minY, y);
                    maxY = max(maxY, y);
                }

                int area = (maxX-minX)*(maxY-minY);
                //cout << area << endl;
                    
                ans = min(ans, area);
            }
        }
    }
    cout << ans << '\n';
}