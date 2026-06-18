#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int parent[N];
int dist_to_parent[N];
// distance to parent
int rnk[N];

void make_set(int n)
{
    for(int i = 1; i <= n; i++)
    {
        parent[i] = i;
        dist_to_parent[i] = 0;
        rnk[i] = 0;
    }
}


// returns {root, distance to root}


pair<int,int> find_parent(int v)
{
    if(v == parent[v])
        return {v, 0};

    auto res = find_parent(parent[v]);

    parent[v] = res.first;

    dist_to_parent[v] += res.second;

    return {parent[v], dist_to_parent[v]};
}

void Union(int a, int b)
{
    auto A = find_parent(a);
    auto B = find_parent(b);

    a = A.first;
    b = B.first;

    if(a == b)
        return;

    // CONDITION STYLE (easy understanding)

    // CASE 1: a has bigger rank
    if(rnk[a] > rnk[b])
    {
        parent[b] = a;
        dist_to_parent[b] = 1;
    }

    // CASE 2: b has bigger rank
    else if(rnk[a] < rnk[b])
    {
        parent[a] = b;
        dist_to_parent[a] = 1;
    }

    // CASE 3: equal rank
    else
    {
        parent[b] = a;
        dist_to_parent[b] = 1;
        rnk[a]++;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n = 5;
    make_set(n);

    Union(1, 2);
    Union(2, 3);
    Union(3, 4);

    auto res = find_parent(4);

    cout << "Root = " << res.first << "\n";
    cout << "Distance = " << res.second << "\n";

    return 0;
}