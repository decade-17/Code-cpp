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
int cnt[N];

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // freopen("ARR.inp", "r", stdin);
    // freopen("ARR.out", "w", stdout);
    cin >>n;
    int mx = LLONG_MIN;
    for (int i = 1; i <= n; i++){
        int x;
        cin >> x;
        cnt[x]++;
        mx = max(mx, x);
    }
    for (int g = mx; g >= 1; g--){
            int total = 0;
        for (int k = g; k <= mx; k+= g){
            total += cnt[k];
            if(total >= 3) {
                cout << g ;
                return 0;
            }
        }
    }
}
