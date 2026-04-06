#include <bits/stdc++.h>
using namespace std;
 #define int long long
 #define ld long double
const int MAXD = 1000007;
#define fi first
#define se second
#define oo 1e18
const int mod = 1e9 + 7;
const int N = 1e5 + 5;
int n, k, a[N];

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("koi.inp", "r", stdin);
    freopen("koi.out", "w", stdout);
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    sort(a + 1, a + n + 1);
    if (k >= n) {
        cout << n;
        return 0;
    }
    int total = a[n] + 1 - a[1];
    vector<int> gap;
    for (int i = 1; i < n; i++){
        int g = a[i + 1] - a[i] - 1;
        if (g > 0) gap.push_back(g);
    }
    sort(gap.rbegin(), gap.rend());
    int s = min(k - 1, (int)gap.size());
    for (int i = 0; i < s; i++) total -= gap[i];

    cout << total;
}


