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




const int N = 200005;
const int K = 20;

int a[N];
int st[N][K + 1];
int lg[N];


void build(int n) {
    for (int i = 2; i <= n; i++) {
         lg[i] = lg[i / 2] + 1;
    }

    for (int i = 1; i <= n; i++) {
        st[i][0] = a[i];
    }

    for (int j = 1; j <= K; j++) {
        for (int i = 1; i + (1LL << j) - 1 <= n; i++) {
            st[i][j] = min(st[i][j - 1],
                           st[i + (1LL << (j - 1))][j - 1]);
        }
    }
}

int query(int l, int r) {
    int j = lg[r - l + 1];
      
    return min(st[l][j],
               st[r - (1LL << j) + 1][j]);

               
}

void solve() {

    // Code Here


    int n;
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    build(n);

     
    int q;
    cin >> q;

    while (q--) {
        int l, r;
        cin >> l >> r;

        cout << query(l, r) << '\n';
    }

}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int tc = 1;
    cin >> tc;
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

 
 




 
