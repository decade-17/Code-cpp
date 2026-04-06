#include <bits/stdc++.h>
using namespace std;
 #define int long long
 #define ld long double
const int MAXD = 1000007;
#define fi first
#define se second
const int mod = 1e9 + 7;
const int N = 257;

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // freopen("ARR.inp", "r", stdin);
    // freopen("ARR.out", "w", stdout);
    int n, m;
    cin >> n >> m;
    int b = 0, l = 0, t = n * (n + 1) / 2;
    for (int i = 1; i <= n; i++){
        int x;
        cin >> x;
        if (x < m){
            l++;
        }
        else {
            b += l * (l + 1) / 2;
            l = 0;
        }
    }
    b += l * (l + 1) / 2;
    cout << t - b;
}


