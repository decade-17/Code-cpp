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
vector<int> cnt[N];
vector<int> val;
int gcd(int x, int y){
    if (y == 0) return x;
    return gcd(y,x % y);
}
void build(int id, int l, int r){
    if(l == r) {
        t[id] = a[l];
        return;
    }
    int mid = (l+ r) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    t[id] = gcd(t[id * 2], t[id * 2 + 1]);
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
// void update(int id, int l, int r, int u, int v, int val){
//     if (l > v || r < u) return 0;
//     if (u <= l && v >= r){
//         t[id] += val;
//         lazy[id] += val;
//         return;
//     }
//     down(id);
//     int mid = (l + r) / 2;
//     update(id * 2, l, mid, u, v, val);
//     update(id * 2 + 1, mid + 1, r, u, v, val);
//     t[id] = min(t[id * 2], t[id * 2 + 1]);
// }
int get(int id, int l, int r, int u, int v){
    if (v < l || u > r) return 0;
    if (u <= l && v >= r) return t[id];
    int mid = (l + r )/ 2;
    int t1 = get(id * 2, l, mid, u, v);
    int t2 = get(id * 2 + 1, mid + 1, r, u, v);
    return gcd(t1, t2);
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
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i], val.push_back(a[i]);
    sort(val.begin(), val.end());
    build(1, 1, n);
    val.erase(unique(val.begin(), val.end()), val.end());
    for (int i = 1; i <= n; i++){
        a[i] = lower_bound(val.begin(), val.end(), a[i]) - val.begin();
    }
    for (int i = 1; i <= n; i++){
        cnt[a[i]].push_back(i);
    }
    cin >> m;
    for (int i = 1; i <= m; i++){
        int l, r;
        cin >> l >> r;
        int x = get(1, 1, n, l, r);
        int x_nen = lower_bound(val.begin(), val.end(), x) - val.begin();
        if(val[x_nen] != x || x_nen >= val.size()) {
            cout << r - l + 1<< endl;
            continue;
        }
        else {
            int v = upper_bound(cnt[x_nen].begin(), cnt[x_nen].end(), r) - cnt[x_nen].begin() - 1;
            int u = lower_bound(cnt[x_nen].begin(), cnt[x_nen].end(), l) - cnt[x_nen].begin();
            cout <<  r - l + 1 - (v - u + 1) << endl;
        }
    }
}




