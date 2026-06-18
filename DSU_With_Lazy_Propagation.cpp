/**
 * Problem: Experience (Disjoint Set Union with Lazy Propagation)
 * Language: C++
 * Time Complexity: O(M * alpha(N)) per query, which is nearly O(1) amortized.
 * Space Complexity: O(N)
 */

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

const int MAXN = 200005;

// Global arrays for DSU

int parent_arr[MAXN];
int rank_arr[MAXN];
int lazy[MAXN];

/**
 * Enhanced find_set function that performs Path Compression 
 * while correctly updating the lazy values along the path.
 */
int find_set(int v) {
    if (v == parent_arr[v]) {
        return v;
    }
    
    int old_parent = parent_arr[v];
    int root = find_set(old_parent);
    
   
    if (root != old_parent) {
       
        lazy[v] += lazy[old_parent];
       
        parent_arr[v] = root;
    }
    
    return root;
}

/**
 * Returns the total experience points accumulated by element 'v'.
 * Time Complexity: O(alpha(N)) due to path compression in find_set.
 */
int get_exp(int v) {
    int root = find_set(v);
    if (v == root) {
        return lazy[v];
    }
   
    return lazy[v] + lazy[root];
}

/**
 * Unites the sets containing 'a' and 'b' using Union by Rank.
 * 
 * 
 */
void union_sets(int a, int b) {
    int root_a = find_set(a);
    int root_b = find_set(b);
    if(root_a==root_b) return;

    if(rank_arr[root_a]<rank_arr[root_b]){
        parent_arr[root_a]=root_b;
        lazy[root_a]-=lazy[root_b];

    }else if(rank_arr[root_a]>rank_arr[root_b]){
        parent_arr[root_b]=root_a;
        lazy[root_b]-=lazy[root_a];

    }else{
        rank_arr[root_a]++;
        parent_arr[root_b]=root_a;
        lazy[root_b]-=lazy[root_a];

    }
    
}

int main() {
    // Fast I/O for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    // Initialize DSU structures
    for (int i = 1; i <= n; i++) {
        parent_arr[i] = i;
        rank_arr[i] = 0;
        lazy[i] = 0;
    }

    // Process all queries
    for (int i = 0; i < m; i++) {
        string type;
        cin >> type;

        if (type == "join") {
            int x, y;
            cin >> x >> y;
            union_sets(x, y);
        } 
        else if (type == "add") {
            int x, v;
            cin >> x >> v;
            int root = find_set(x);
            // Add the experience points to the root of the component
            lazy[root] += v;
        } 
        else if (type == "get") {
            int x;
            cin >> x;
            cout << get_exp(x) << "\n";
        }
    }

    return 0;
}