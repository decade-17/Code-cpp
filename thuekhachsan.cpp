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
const int N = 5e5 + 5;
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
    t[id] = max(t[id * 2], t[id * 2 + 1]);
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
void update(int id, int l, int r, int pos, int val){
    if (l > pos || r < pos) return;
    if (l == r) {
        t[id] += val;
        return;
    }
    int mid = (l + r) / 2;
    update(id * 2, l, mid, pos, val);
    update(id * 2 + 1, mid + 1, r, pos, val);
    t[id] = max(t[id * 2], t[id * 2 + 1]);
}
int get(int id, int l, int r, int u, int v){
    if (v < l || u > r) return -oo;
    if (l == r) return r;
    int mid = (l + r )/ 2;
    int t1 = get(id * 2, l, mid, u, v);
    int t2 = get(id * 2 + 1, mid + 1, r, u, v);
    return max(t1, t2);
}
int walkL(int id, int l, int r, int val){
    if(t[id] < val) return 0;
    if (l == r) return l;
    int mid = ((l + r)) / 2;
    int res = walkL(id * 2, l, mid, val);
    if (res != 0) return res;
    return walkL(id * 2 + 1, mid + 1, r, val);
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    //freopen("SWMIN2.INP", "r", stdin);
    //freopen("SWMIN2.OUT", "w", stdout);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    for (int i = 1; i <= m; i++){
        int x;
        cin >> x;
        int pos = walkL(1, 1, n, x);
        cout << pos << " " ;
        if (pos != 0){
            update(1, 1, n, pos, -x);
        }
    }
}




