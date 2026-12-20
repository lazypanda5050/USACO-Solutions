#include <bits/stdc++.h>
using namespace std;

int main(){
	cin.tie(0)->sync_with_stdio(false);
	int T;
	cin >> T;
	while (T--){
		int n,k;
    string r,b;
    cin >> n >> k >> r;
    
    vector<pair<int, int>> c(k, {0, 1});
		b = string(k, '0');
		b.reserve(n);

		for (int i = 0; i < n - k; i++) {
			b += ((b[i] == '1') ^ (r[i] == '1') ^ (r[i + 1] == '1')) + '0';
			c[i % k].first += b[b.size() - 1] - '0';
			c[i % k].second++;
		}

    // compute minimum
		int m = INT_MAX, count = 0;
		bool p = false;
		for (auto &[ones, len] : c) {
			count += min(ones, len - ones);   // len-ones is the number of 0 bits
			m = min(m, abs(2 * ones - len));  // ones-(len-ones)
			p ^= (ones >= len - ones);        // parity counter
		}
		if (p != (r[0] == '1')) count += m;
		cout << count << ' ';

    // compute maximum
		m = INT_MAX;
		count = 0;
		p = false;
		for (auto &[ones, len] : c) {
			count += max(ones, len - ones);
			m = min(m, abs(len - 2 * ones));
			p ^= (2 * ones <= len);  // opposite flip condition
		}
		if (p != (r[0] == '1')) count -= m;
		cout << count << '\n';
	}
}
