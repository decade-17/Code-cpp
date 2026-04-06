#include <bits/stdc++.h>
using namespace std;
#define int long long
 #define ld long double
const int MAXD = 1000007;
#define fi first
#define se second
#define pb push_back
#define endl "\n"
#define oo 1e18
const int mod = 1e9 + 7;
const int MAXSI = 2e7 + 5;
const int N = 2e5 + 5;
int n, q, tMax[4 * N], tCnt[4 * N], a[N];
struct query{
    int type, p, x, pos;
};
void build1(int id, int l, int r){
    if(l == r){
        tCnt[id] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build1(id * 2, l, mid);
    build1(id * 2 + 1, mid + 1, r);
    tCnt[id] = tCnt[id * 2] + tCnt[id * 2 + 1];
}
int walk(int id, int l, int r, int k){
    tCnt[id]--;
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (tCnt[id * 2] >= k){
        return walk(id * 2, l, mid, k);
    }
    else return walk(id * 2 + 1, mid + 1, r, k - tCnt[id * 2]);
}
void build2(int id, int l, int r){
    tCnt[id] = 0;
    tMax[id] = 0;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build2(id * 2, l, mid);
    build2(id * 2 + 1, mid + 1, r);
}
void update(int id, int l, int r, int pos, int val){
    if ( l == r){
        tCnt[id] = 1;
        tMax[id] = val;
        return;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) update(id * 2, l, mid, pos, val);
    else update(id * 2 + 1, mid + 1, r, pos, val);
    tCnt[id] = tCnt[id * 2] + tCnt[id * 2 + 1];
    tMax[id] = max(tMax[id * 2], tMax[id * 2 + 1]);
}
int find_kth(int id, int l, int r, int k){
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (tCnt[id * 2] >= k) return find_kth(id * 2, l, mid, k);
    else return find_kth(id * 2 + 1, mid + 1, r, k - tCnt[id * 2]);
}
int getMax(int id, int l, int r, int u, int v){
    if (u > r || v < l) return 0;
    if (u <= l && v >= r) return tMax[id];
    int mid = (l + r) >> 1;
    return max(getMax(id * 2, l, mid, u, v), getMax(id * 2 + 1, mid + 1, r, u, v));
}
void getRem(int id, int l, int r, vector<int>& init){
    if (!tCnt[id]) return;
    if (l == r){
        init.push_back(r);
        return;
    }
    int mid = (l + r) >> 1;
    getRem(id * 2, l, mid, init);
    getRem(id * 2 + 1, mid + 1, r, init);
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // freopen("lm.inp", "r", stdin);
    // freopen("lm.out", "w", stdout);
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<query> queries(q);
    int m = n;
    for (int i = 0; i < q; i++){
        cin >> queries[i].type >> queries[i].p >> queries[i].x;
        if (queries[i].type == 1) m++;
    }
    build1(1, 1, m);
    for (int i = q - 1; i >= 0; i--){
        if (queries[i].type == 1){
            queries[i].pos = walk(1, 1, m, queries[i].p);
        }
    }
    vector<int> init;
    init.push_back(0);
    getRem(1, 1, m, init);
    build2(1, 1, m);
    for (int i = 1; i <= n; i++){
        update(1, 1, m, init[i], a[i]);
    }
    for (int i = 0; i < q; i++){
        if (queries[i].type == 1){
            update(1, 1, m, queries[i].pos, queries[i].x);
        }
        else {
            int L = find_kth(1, 1, m, queries[i].p);
            int R = find_kth(1, 1, m, queries[i].x);
            cout << getMax(1, 1, m, L, R) << endl;
        }
    }
}
