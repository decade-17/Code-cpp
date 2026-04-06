#include <bits/stdc++.h>
using namespace std;
 #define int long long
 #define ld long double
const int MAXD = 1000007;
#define fi first
#define se second
const int mod = 1e9 + 7;
const int N = 1e6 + 5;
int n, d;
int cnt[N], a[N], s[N];

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // freopen("ARR.inp", "r", stdin);
    // freopen("ARR.out", "w", stdout);
    cin >> n >> d;
    int res = 0;
    for (int i = 1; i<= n; i++) cin >> a[i], s[i] = s[i - 1] + a[i];
    for (int i = 1; i <= n; i++){
        cnt[(s[i - 1] % d + d) % d]++;
        res += cnt[(s[i] % d + d) % d];
    }
    cout << res;
}
