#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Possible operations: min, max, gcd, lcm, & (AND), | (OR)
struct SparseTable { // operation: min
    int n, P;
    vector<vector<int>> spt;

    // Time: O(n log n) | Space: O(n log n)
    SparseTable(const vector<int>& arr) { 
        n = ssize(arr);
        P = __lg(n);
        spt.assign(P + 1, vector<int>(n));
        spt[0] = arr;

        for (int i = 1; i <= P; i++)
        {
            int k = 1 << i;
            for (int j = 0; j < n - (k - 1); j++)
            {
                spt[i][j] = min(spt[i - 1][j], spt[i - 1][j + (k >> 1)]);
            }
        }
    }
    
    // Time: O(1)
    int range_query(int l, int r) { 
        int len = r - l + 1;
        int i = __lg(len);  // potenza di 2 più vicina a len
        int k = 1 << i;

        return min(spt[i][l], spt[i][l + len - k]);
    }
};