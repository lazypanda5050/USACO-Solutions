#include <bits/stdc++.h>
using namespace std;

signed main(){
    freopen("highcard.in", "r", stdin);
    freopen("highcard.out", "w", stdout);
    int n; cin >> n;
    
    vector<bool> elsieCards(2*n, false);
    for (int i = 0; i < n; i++){
        int a;
        cin >> a;
        a--;
        elsieCards[a] = true;
    }
    
    vector<int> bessie;
    vector<int> elsie;
    
    for (int i = 0; i < 2*n; i++){
        if (elsieCards[i]) elsie.push_back(i);
        else bessie.push_back(i);
    }
    
    int ans = 0;
    int l = 0, r = 0;
    while (l < n && r < n){
        if (bessie[l] > elsie[r]){
            ans++, l++, r++;
        }
        else{
            l++; // if bessie loses, because elsie's card is the lowest she has, bessie's card will always lose, so we assign it to the highest card and shift down bessie's cards
        }
    }
    
    cout << ans << '\n';
}