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
int a[705][705], dp1[490005], dp2[490005], cnt[2 * 705];
int t[4 * 490005 ], lazy[4 * 705];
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
void update(int id, int l, int r, int pos, int val){
    if (l > pos || r < pos) return;
    if (l == r) {
        t[id] = max(t[id], val);
        return;
    }
    int mid = (l + r) / 2;
    update(id * 2, l, mid, pos, val);
    update(id * 2 + 1, mid + 1, r, pos, val);
    t[id] = max(t[id * 2], t[id * 2 + 1]);
}
void update2(int id, int l, int r, int pos, int val){
    if (l > pos || r < pos) return;
    if (l == r) {
        t[id] = val;
        return;
    }
    int mid = (l + r) / 2;
    update2(id * 2, l, mid, pos, val);
    update2(id * 2 + 1, mid + 1, r, pos, val);
    t[id] = max(t[id * 2], t[id * 2 + 1]);
}
int get(int id, int l, int r, int u, int v){
    if (v < l || u > r) return -oo;
    if (l == r) return t[id];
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
    vector<pair<int, int>> val[490000 + 5];
    for (int i = 1; i <= n; i++ ){
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
            val[a[i][j]].push_back({i, j});
        }
    }
    for (int i = 1; i <= n * n; i++) sort(val[i].begin(), val[i].end());
    for (int x = 1; x <= n * n; x++){
        if(val[x].empty()) continue;
        for (int i = 0; i < val[x].size() ; i++){
            pair<int, int> td = val[x][i];
            dp1[i] = get(1, 1, n * n, 1, td.se) + 1;
            update(1, 1, n * n, td.se, dp1[i]);
        }
        for (int i = 0; i < val[x].size() ; i++){
            pair<int, int> td = val[x][i];
            update2(1, 1, n * n, td.se, 0);
        }
        for (int i = val[x].size() - 1; i >= 0; i--){
            pair<int, int> td = val[x][i];
            dp2[i] = get(1, 1, n * n, td.se, n * n) + 1;
            update(1, 1, n * n, td.se, dp2[i]);
        }
        for (int i = 0; i < val[x].size(); i++){
            pair<int, int> td = val[x][i];
            update2(1, 1, n * n, td.se, 0);
        }
        for (int i = 0; i < val[x].size(); i++){
            pair<int, int> td = val[x][i];
            cnt[dp1[i] + dp2[i] - 1]++;
        }
    }
    for (int i =1 ; i <= 2 * n -1 ; i++){
        cout << cnt[i] << endl;
    }

}




