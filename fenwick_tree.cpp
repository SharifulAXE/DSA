/*
In The Name Of Allah

From Dust I Have Come
I Will be Dust

Author: AXE

Fenwick Tree / Binary Indexed Tree
*/

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define nl "\n"


// ============================================================
//                 FENWICK TREE / BIT
// ============================================================

struct FenwickTree
{
    int n;
    vector<int> bit;

    // Constructor
    FenwickTree(int n)
    {
        this->n = n;
        bit.assign(n + 1, 0);
    }


    // --------------------------------------------------------
    // Add 'val' to index 'idx'
    // Time Complexity: O(log N)
    // --------------------------------------------------------

    void update(int idx, int val)
    {
        while(idx <= n)
        {
            bit[idx] += val;
            idx += idx & -idx;
        }
    }


    // --------------------------------------------------------
    // Remove 'val' from index 'idx'
    // Time Complexity: O(log N)
    // --------------------------------------------------------

    void remove(int idx, int val)
    {
        update(idx, -val);
    }


    // --------------------------------------------------------
    // Prefix Sum: sum of [1 ... idx]
    // Time Complexity: O(log N)
    // --------------------------------------------------------

    int query(int idx)
    {
        int sum = 0;

        while(idx > 0)
        {
            sum += bit[idx];
            idx -= idx & -idx;
        }

        return sum;
    }


    // --------------------------------------------------------
    // Range Sum: sum of [l ... r]
    // Time Complexity: O(log N)
    // --------------------------------------------------------

    int rangeQuery(int l, int r)
    {
        return query(r) - query(l - 1);
    }
};


// ============================================================
//                         SOLVE
// ============================================================

void solve()
{
    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1);

    FenwickTree fw(n);


    // Initial array
    for(int i = 1; i <= n; i++)
    {
        cin >> a[i];

        fw.update(i, a[i]);
    }


    while(q--)
    {
        int type;
        cin >> type;


        // Point Update
        if(type == 1)
        {
            int idx, val;
            cin >> idx >> val;

            // Remove old value
            fw.remove(idx, a[idx]);

            // Change array value
            a[idx] = val;

            // Add new value
            fw.update(idx, a[idx]);
        }


        // Range Query
        else
        {
            int l, r;
            cin >> l >> r;

            cout << fw.rangeQuery(l, r) << nl;
        }
    }
}


// ============================================================
//                         MAIN
// ============================================================

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc = 1;
    // cin >> tc;

    while(tc--)
    {
        solve();
    }

    return 0;
}