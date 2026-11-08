#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 3003;
int lcp[MAX_N][MAX_N]; // lcp[i][j] = the max k where S[i...i+k] = S[j...j+k]
int maxlex[MAX_N][MAX_N]; // maxlex[p][l] = the max pos < p where S[pos...pos+l] <= S[p...p+l]
int aft[MAX_N][MAX_N]; // aft[p][l] = the min pos > p where S[pos...pos+l] < S[p...p+l]
int lk[MAX_N][MAX_N]; // lk[l][k] = ps of the number of winning positions for the pair (k, l)

int compare(string& genome, int i, int j, int k) {
  // -1: i < j, 0: i = j, 1: i > j
  if (lcp[i][j] >= k){
    return 0;
  }
  return (genome[i+lcp[i][j]] < genome[j+lcp[i][j]] ? -1 : 1);
}

int main() {
  int n;
  cin >> n;

  string genome;
  cin >> genome;

  for (int i = n-1; i >= 0; i--) {
    for (int j = n-1; j >= 0; j--) {
      if (genome[i] == genome[j]){
        lcp[i][j] = lcp[i+1][j+1]+1;
      }
    }
  }

  for (int p = 0; p < n; p++) {
    int pos = p-1;
    for (int l = 1; l <= n-p; l++) {
      while (pos >= 0 && compare(genome, p, pos, l) == -1){
        pos--;
      }
      maxlex[p][l] = pos;
    }

    pos = p+1;
    for (int l = n-p; l >= 1; l--) {
      while (pos < n-l+1 && compare(genome, p, pos, l) != 1){
        pos++;
      }
      aft[p][l] = pos;
    }

    for (int l = 1; l <= n-p; l++) {
      lk[l][l]++;
      lk[l][(aft[p][l]-1)-(maxlex[p][l]+1)+l+1]--;
    }
  }

  vector<int> count(n+1);
  for (int l = 1; l <= n; l++) {
    int ps = 0;
    for (int k = l; k <= n; k++) {
      ps += lk[l][k];
      count[ps]++;
    }
  }

  for (int i = 1; i <= n; i++){
    cout << count[i] << endl;
  }
}
