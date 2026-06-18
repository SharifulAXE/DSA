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
 

const int N = 100005;

int parent[N];
int Rank[N];

void make_set(int n)
{
    for(int i = 1; i <= n; i++)
    {
        parent[i] = i;
        Rank[i] = 0;
    }
}


int find_parent(int v)
{
    if(parent[v] == v)
        return v;

    return parent[v] = find_parent(parent[v]);
}


void Union(int a, int b)
{
    a = find_parent(a);
    b = find_parent(b);
    // that's means cycle present
    if(a == b)
        return;

    if(Rank[a]>Rank[b]){
        parent[b]=a;
    }else if(Rank[a]<Rank[b]){
        parent[a]=b;
    }else{
      parent[b]=a;
      Rank[a]++;
    }
}


void solve() {

 
    int n = 5;

    make_set(n);

    Union(1, 2);
    Union(2, 3);
 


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