/*
In The Name Of Allah

From Dust I Have Come I Will be Dust

Author: AXE

From: Fuking University London
*/

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;


/*
Special work set
S.order_of_key(k) it work koto gulo k er theke kom number ache
S.find_by_order(k) kth index er valu koto eita bole dibe
there are both log(n) doing work, work any type int,float,double,pair<int,int> just change
*/

typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> pbds;

#define nl "\n"
#define int long long
#define yes cout << "YES" << nl;
#define no cout << "NO" << nl;
#define vi vector<int>
#define ip(x) for(auto &it : x) cin >> it
#define all(x) x.begin(),x.end()


/* ---------- Segment Tree ---------- */

const int N = 2e5 + 5;

int a[N], seg[4 * N];

void build(int node, int l, int r) {
    if (l == r) {
        seg[node] = a[l];
        return;
    }

    int mid = (l + r) / 2;

    build(node * 2, l, mid);
    build(node * 2 + 1, mid + 1, r);

    seg[node] = seg[node * 2] + seg[node * 2 + 1];
}

void update(int node, int l, int r, int pos, int val) {
    if (l == r) {
        seg[node] = val;
        return;
    }

    int mid = (l + r) / 2;

    if (pos <= mid)
        update(node * 2, l, mid, pos, val);
    else
        update(node * 2 + 1, mid + 1, r, pos, val);

    seg[node] = seg[node * 2] + seg[node * 2 + 1];
}

int query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql)
        return 0;

    if (ql <= l && r <= qr)
        return seg[node];

    int mid = (l + r) / 2;

    return query(node * 2, l, mid, ql, qr)
         + query(node * 2 + 1, mid + 1, r, ql, qr);
}


void solve() {

    // Code Here

}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int tc = 1;
    // cin >> tc;
    while(tc--){
        solve();
    }
}

/**
░█████╗░░░░░░░░░░░░░░░
██╔══██╗░░██╗░░░░██╗░░
██║░░╚═╝██████╗██████╗
██║░░██╗╚═██╔═╝╚═██╔═╝
╚█████╔╝░░╚═╝░░░░╚═╝░░
░╚════╝░░░░░░░░░░░░░░░
**/