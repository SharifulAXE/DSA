

/*
In The Name Of Allah

From Dust I Have Come I Will be Dust

Author: Md. Shariful Islam Sijan
*/

#include <bits/stdc++.h>
using namespace std;
#define nl "\n"
#define int long long
#define yes cout << "YES" << nl;
#define no cout << "NO" << nl;
#define vi vector<int>
#define ip(x) for(auto &it : x) cin >> it
#define all(x) x.begin(),x.end()


const int N = 200005;

int parent[N];
int ans[N];

struct Query {
    int l, r, c;
};

int find_parent(int v)
{
    if(parent[v] == v)
        return v;

    return parent[v] = find_parent(parent[v]);
}


void solve() {

    // Code Here

    int n, m;
    cin >> n >> m;

    vector<Query> q(m);

    for(int i = 0; i < m; i++)
    {
        cin >> q[i].l >> q[i].r >> q[i].c;
    }

    // initialization
    for(int i = 1; i <= n + 1; i++)
    {
        parent[i] = i;
    }

    // process in reverse order 
    for(int i = m - 1; i >= 0; i--)
    {
        int l = q[i].l;
        int r = q[i].r;
        int c = q[i].c;

        for(int v = find_parent(l); v <= r; v = find_parent(v))
        {
            ans[v] = c;
            parent[v] = v + 1; // mark as painted (skip next time)
        }
    }

    for(int i = 1; i <= n; i++)
    {
        cout << ans[i] << " ";
    }
    cout << "\n";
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




  