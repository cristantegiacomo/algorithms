#include <bits/stdc++.h>
using namespace std;
using ll = long long;

class FenwickTree {
private:
    vector<ll> tree;
    int n;

public:
    FenwickTree(const vector<int>& arr) {
        n = ssize(arr);
        tree.assign(n + 1, 0); // 1-indexed

        // O(N log N) build
        for (int i = 1; i <= n; i++) 
            add(i, arr[i - 1]);

        /* O(N) build (tree = arr, and for each element in tree its parent is updated)
        for (int i = 1; i <= n; i++) {
            tree[i] += arr[i - 1];
            int parent = i + (i & -i);
            if (parent <= n)
                tree[parent] += tree[i];
        } */
    }

    ll sum(int k) { // calculates sum in range [1, k]
        ll s = 0;
        while (k >= 1)
        {
            s += tree[k];
            k -= k & -k;
        }
        return s;
    }
    
    void add(int k, ll x) { // adds x to the element at position k (1-based)
        while (k <= n)
        {
            tree[k] += x;
            k += k & -k;
        }   
    }
};    


// AtCoder Library Practice Contest
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, Q; cin >> N >> Q;

    vector<int> arr(N); for (int i = 0; i < N; i++) cin >> arr[i];

    FenwickTree fwk = FenwickTree(arr);

    while (Q--)
    {
        bool print; cin >> print;

        if (!print) // add
        {
            int k, x; cin >> k >> x;
            k++;
            fwk.add(k, x);
        }
        else // print [left, right)
        {
            int left, right; cin >> left >> right;
            left++;
            cout << fwk.sum(right) - fwk.sum(left - 1) << '\n';
        }
    }

} // main