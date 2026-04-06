// code by Decade0107
#include <bits/stdc++.h>
using namespace std;
 #define ld long double
const int MAXD = 1000007;
#define fi first
#define se second
#define pb push_back
#define oo 1e18
#define endl "\n"
#define int long long
const int mod = 1e9 + 7;
const int N = 3e5 + 5;
int n, m;
int a[N];
int t[4 * N], lazy[4 * N];
void build(int id, int l, int r){
    if(l == r) {
        t[id] = a[l];
        return;
    }
    int mid = (l+ r) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    t[id] = min(t[id * 2], t[id * 2 + 1]);
}
void down(int id){
    if (lazy[id] != 0){
        t[id * 2] += lazy[id];
        t[id * 2 + 1] += lazy[id];
        lazy[id * 2] += lazy[id];
        lazy[id * 2 + 1] += lazy[id];
        lazy[id] = 0;
    }
}
void update(int id, int l, int r, int u, int v, int val){
    if (l > v || r < u) return;
    if (u<=l && r<=v) {
        t[id] += val;
        lazy[id] += val;
        return;
    }
    int mid = (l + r) / 2;
    down(id);
    update(id * 2, l, mid, u, v, val);
    update(id * 2 + 1, mid + 1, r, u, v, val);
    t[id] = min(t[id * 2], t[id * 2 + 1]);
}
int get(int id, int l, int r, int u, int v){
    if (v < l || u > r) return -oo;
    if (l == r) return r;
    int mid = (l + r )/ 2;
    int t1 = get(id * 2, l, mid, u, v);
    int t2 = get(id * 2 + 1, mid + 1, r, u, v);
    return max(t1, t2);
}
int walkL(int id, int l, int r, int u, int v, int k){
    if ( l > v || r < u) return -1;
        if (t[id] > k){
            return -1;
        }

    if (l == r){
//        if (t[id] > k) return -1;
        return r;
    }
    int mid = (l + r) / 2;
    down(id);
    int res = walkL(id * 2, l, mid, u, v, k);
    if (res != -1) return res;
    return walkL(id * 2 + 1, mid + 1, r, u, v, k);
}
int walkR(int id, int l, int r, int u, int v, int k){
    if ( l > v || r < u) return -1;
    if (t[id] > k) return -1;
    if (l == r){
        return r;
    }
    int mid = (l + r) / 2;
    down(id);
    int res = walkR(id * 2 + 1, mid + 1, r, u, v, k);
    if (res != -1) return res;
    return walkR(id * 2, l, mid, u, v, k);
}
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    //freopen("SWMIN2.INP", "r", stdin);
    //freopen("SWMIN2.OUT", "w", stdout);
    cin >> n >> m;
    for (int i = 1; i <= n ;i++) cin >> a[i];
    build(1, 1, n);
    for (int i = 1; i <= m;i++){
        int type, x, y,u, v,  k;
        cin >> type;
        if (type == 1){
            cin >> u >> v >> k;
            update(1, 1, n, u, v, k);
        }
        else {
                cin >> x >> y >> k;
            cout << walkL(1, 1, n, x, y, k) << " " << walkR(1, 1, n, x, y, k) << endl;
        }
    }
}



