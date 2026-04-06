#include <bits/stdc++.h>
using namespace std;
 #define int long long
 #define ld long double
const int MAXD = 1000007;
#define fi first
#define se second
const int mod = 1e9 + 7;
const int N = 3e6 + 5;
int n, m;
int a[505][505], c[505], b[505], s[505], col[505][505];

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // freopen("ARR.inp", "r", stdin);
    // freopen("ARR.out", "w", stdout);
    cin >> n >> m;
    for (int i = 1; i <= n; i++){
        for (int j = 1 ; j <= m; j++) cin >> a[i][j];
    }
    for (int j = 1; j <= m; j++){
        for (int  i= 1; i <= n; i++){
            col[i][j] = col[i - 1][j] + a[i][j];
        }
    }
    int ans = LLONG_MIN;
    for (int top = 1; top <= n; top++){
        for (int bot = top + 1; bot <= n; bot++){
            for (int j = 1; j <= m; j++){
                b[j] = a[bot][j] + a[top][j];
                c[j] = col[bot - 1][j] - col[top][j];
                s[j] = s[j - 1] + b[j];
            }
            int best = b[1] + c[1] - s[1];
            for (int r = 2; r <= m; r++){
                int cur = best + b[r] + c[r] + s[r - 1];
                ans = max(ans, cur);
                int val = b[r] + c[r] - s[r];
                best = max(best, val);
            }
        }
    }
    cout << ans;
}
