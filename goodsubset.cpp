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
pair<int, pair<int, int>> a[N];
int t[4 * N], lazy[4 * N];
void build(int id, int l, int r){
    if(l == r) {
        t[id] = l;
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
    if (u <= l && v >= r){
        t[id] += val;
        lazy[id] += val;
        return;
    }
    down(id);
    int mid = (l + r) / 2;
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

int walkR(int id, int l, int r, int val){ 
    if (t[id] > val) return 0;
    if (l == r){
        return l;
    }
    int mid = ((l + r)) / 2;
    down(id);
    int res = walkR(id * 2 +1, mid +1, r, val);
    if (res != 0) return res;
    return walkR(id * 2, l, mid,  val);
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    //freopen("SWMIN2.INP", "r", stdin);
    //freopen("SWMIN2.OUT", "w", stdout);
    cin >> n >> m;
    for (int i = 1; i <= n; i++){
        cin >> a[i].se.fi >> a[i].se.se >> a[i].fi;
    }
    sort(a + 1, a + n + 1);
    int j = 1, res = 1e9;
    for (int i = 1; i <= n; i++){
        int l, r, w;
        l = a[i].se.fi;
        r = a[i].se.se;
        int w2 = a[i].fi;
        update(1, 1, m - 1, l, r - 1, 1);
        bool ok = false;
        if (t[1] > 0) ok = true;
        while(t[1] != 0){
            int u = a[j].se.fi;
            int v = a[j].se.se;
            update(1, 1, m - 1, u, v -1. , -1);
            j++;
        }
        if(ok == true) res = min(res, w2 - a[j - 1].fi);
    }
    cout << res;
}




