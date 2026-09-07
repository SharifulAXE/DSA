
#include <bits/stdc++.h>
using namespace std;

/*
    ============================================================
                        MO'S ALGORITHM
    ============================================================

    Mo's Algorithm is an offline query processing technique.

    It is mainly used for problems where we have many queries
    on a static array and can efficiently add/remove one element
    from the current range.

    Query format:
        [L, R]

    Query is stored as:
        {{L, R}, index}

    where:
        L     -> Left endpoint
        R     -> Right endpoint
        index -> Original query index


    ------------------------------------------------------------
    COMPLEXITY
    ------------------------------------------------------------

    Sorting:
        O(Q log Q)

    Pointer Movement:
        Approximately O((N + Q) * sqrt(N))

    Total complexity depends on the complexity of:
        add()
        remove_element()


    ------------------------------------------------------------
    IMPORTANT
    ------------------------------------------------------------

    This is a generic template.

    For every new problem, mainly modify:

        1. add()
        2. remove_element()
        3. current_answer

    ============================================================
*/


// ============================================================
// CONSTANTS
// ============================================================

const int MAXN = 100005;


// ============================================================
// GLOBAL VARIABLES
// ============================================================

int N, Q;
int BLOCK_SIZE;

int arr[MAXN];

long long current_answer = 0;
long long answer[MAXN];


// ============================================================
// QUERY
// ============================================================
//
// queries[i].first.first   -> L
// queries[i].first.second  -> R
// queries[i].second        -> Original query index
//
// Example:
//
//     queries[i] = {{2, 7}, 0};
//
// means:
//
//     L   = 2
//     R   = 7
//     idx = 0
//
// ============================================================

pair<pair<int, int>, int> queries[MAXN];


// ============================================================
// ADD
// ============================================================
//
// Adds arr[index] to the current range.
//
// Modify this function according to the problem.
//
// ============================================================

  void add(int index)
{
    // Example:
    // current_answer += arr[index];

    // TODO:
    // Write problem-specific logic here.
}


// ============================================================
// REMOVE
// ============================================================
//
// Removes arr[index] from the current range.
//
// This should be the reverse operation of add().
//
// ============================================================

  void remove_element(int index)
{
    // Example:
    // current_answer -= arr[index];

    // TODO:
    // Write problem-specific logic here.
}


// ============================================================
// MO'S COMPARATOR
// ============================================================
//
// Queries are sorted in Mo's order.
//
// First:
//     Sort by block of L.
//
// Then:
//     Sort by R.
//
// Zig-zag ordering is used to reduce pointer movement
// in practice.
// ============================================================

 bool mo_cmp(
    const pair<pair<int, int>, int>& A,
    const pair<pair<int, int>, int>& B
)
{
    int blockA = A.first.first / BLOCK_SIZE;
    int blockB = B.first.first / BLOCK_SIZE;

    // Different blocks
    if(blockA != blockB)
        return blockA < blockB;

    // Zig-zag ordering
    if(blockA & 1)
        return A.first.second > B.first.second;

    return A.first.second < B.first.second;
}


// ============================================================
// MAIN
// ============================================================

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    // --------------------------------------------------------
    // Input
    // --------------------------------------------------------

    cin >> N >> Q;


    // --------------------------------------------------------
    // Block size
    // --------------------------------------------------------

    BLOCK_SIZE = max(1, (int)sqrt(N));


    // --------------------------------------------------------
    // Input Array
    // --------------------------------------------------------

    for(int i = 0; i < N; i++)
    {
        cin >> arr[i];
    }


    // --------------------------------------------------------
    // Input Queries
    //
    // Assumption:
    // Queries are 0-indexed.
    //
    // If the input is 1-indexed:
    //
    //     L--;
    //     R--;
    //
    // --------------------------------------------------------

    for(int i = 0; i < Q; i++)
    {
        int L, R;

        cin >> L >> R;

        queries[i] = {{L, R}, i};
    }


    // --------------------------------------------------------
    // Sort Queries
    // --------------------------------------------------------

    sort(queries, queries + Q, mo_cmp);


    // ========================================================
    // CURRENT RANGE
    // ========================================================
    //
    // Initially:
    //
    //     [0, -1]
    //
    // This represents an empty range.
    //
    // ========================================================

    int mo_left = 0;
    int mo_right = -1;


    // ========================================================
    // PROCESS ALL QUERIES
    // ========================================================

    for(int i = 0; i < Q; i++)
    {
        int L = queries[i].first.first;
        int R = queries[i].first.second;

        int index = queries[i].second;


        // ----------------------------------------------------
        // Move Right Pointer
        // ----------------------------------------------------

        while(mo_right < R)
        {
            ++mo_right;
            add(mo_right);
        }

        while(mo_right > R)
        {
            remove_element(mo_right);
            --mo_right;
        }


        // ----------------------------------------------------
        // Move Left Pointer
        // ----------------------------------------------------

        while(mo_left < L)
        {
            remove_element(mo_left);
            ++mo_left;
        }

        while(mo_left > L)
        {
            --mo_left;
            add(mo_left);
        }


        // ----------------------------------------------------
        // Store Answer
        //
        // The queries were sorted, so we use the original
        // query index to store the answer in correct order.
        // ----------------------------------------------------

        answer[index] = current_answer;
    }


    // ========================================================
    // OUTPUT
    // ========================================================

    for(int i = 0; i < Q; i++)
    {
        cout << answer[i] << '\n';
    }


    return 0;
}
 