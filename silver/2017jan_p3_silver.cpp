#include <bits/stdc++.h>
#define ll long long
using namespace std;

char solve(string s, ll idx){
  if (idx < s.size()){
    // in the string
    return s[idx];
  }

  ll len = s.size();
  while (2*len <= idx){
    len *= 2; // compute half the length of the string that contains idx
  }

  if (len == idx){
    return solve(s, len-1); // first char in second half, return last char in first half
  }

  return solve(s, idx-1-len); // find the char in first half with index shifted
}

signed main(){
  freopen("cowcode.in", "r", stdin);
  freopen("cowcode.out", "w", stdout);
  string s;
  ll n;
  cin >> s >> n;

  cout << solve(s,n-1) << '\n';
}
