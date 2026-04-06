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
int n, c[N], t[4 * N][105], w[N], W, l, r;

struct Node {
    int dp[105];
};
void build(int id, int l, int r){
    if (l == r){
        for (int j = 0; j <= 100; j++){
            if (j >= w[l]) t[id][j] = c[l];
            else t[id][j] = 0; 
        }
        return;
    }
    int mid = (l + r) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    for (int j = 0; j <= 100; j++){
        t[id][j] = 0;
        for (int i = 0 ; i <= j; i++){
            t[id][j] = max(t[id][j], t[id * 2][i] + t[id * 2 + 1][j - i]);
        }
    }
}
Node get(int id, int l, int r, int u, int v){
    if (v < l || u > r){
        Node ans;
        for (int j = 0; j <= 100; j++) ans.dp[j] = -oo;
        ans.dp[0] = 0;
        return ans;
    }
    if (u <= l && r <= v){
        Node ans;
        for (int j = 0; j <= 100; j++){
            ans.dp[j] = t[id][j];
        }
        return ans;
    }

    int mid = (l + r) / 2;
    Node t1 = get(id * 2, l, mid, u, v);
    Node t2 = get(id * 2 + 1, mid + 1, r, u, v);
    Node ans;
    for (int j = 0; j <= 100; j++){
        ans.dp[j] = -oo;
        for (int i = 0; i <= j; i++){
            if (t1.dp[i] != -oo && t2.dp[j - i] != -oo) ans.dp[j] = max(ans.dp[j], t1.dp[i] + t2.dp[j - i]);
        }
    }
    return ans;
}

int dp[105];
void sub1(){
    for (int j = 0; j <= W; j++){
        dp[j] = 0;
    }
    for (int i = l; i <= r; i++){
        int we = w[i];
        int co = c[i];
        for (int j = W; j >= we; j--){
            if (dp[j - we] + co > dp[j]) dp[j] = dp[j - we] + co;
        }
    }
    int res = 0;
    for (int j = 0; j <= W; j++) res = max(res, dp[j]);
    cout << res << endl;
}
void sub23(){
    Node ans = get(1, 1, n, l, r);
        int res = 0;
        for (int j = 0; j <= W; j++) res = max(res, ans.dp[j]);
        cout << res << endl;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("rks.inp", "r", stdin);
    freopen("rks.out", "w", stdout);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> w[i] >> c[i];
    build(1, 1, n);
    int q;
    cin >> q;
    while (q--){
        cin >> l >> r >> W;
        if (r - l <= 100) sub1();
        else sub23();
    }
}


