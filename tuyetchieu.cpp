#include <bits/stdc++.h>
using namespace std;
 #define int long long
 #define ld long double
const int MAXD = 1000007;
#define fi first
#define se second
const int mod = 1e9 + 7;
const int N = 1e6 + 5;
int n, k;
int a[N], f[N] ;

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // freopen("ARR.inp", "r", stdin);
    // freopen("ARR.out", "w", stdout);
    cin >> n >> k;
    int ans = LLONG_MAX;
    vector<int> last(N, -1e7);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        if (i - last[a[i]] < k){
            ans = min(ans, a[i]);
        }
        last[a[i]] = i;
    }
    if (ans == LLONG_MAX) cout << -1;
    else cout << ans;
}

