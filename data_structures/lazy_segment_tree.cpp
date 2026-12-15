#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Segment Tree with Lazy Propagation
struct SegmentTree {
    int n;
    /* NB: ogni nodo contiene il proprio valore seg[ind] (che viene sempre aggiornato subito)
           e in lazy[ind] il valore ancora da trasmettere ai figli */
    vector<ll> seg, lazy;

    // Time: O(n) | Space: O(n)
    SegmentTree(const vector<int>& arr) {
        n = ssize(arr);
        seg.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        build(0, 0, n - 1, arr);
    }
    
    // Time: O(n)
    void build(int ind, int low, int high, const vector<int>& arr) {
        if (low == high) 
        { 
            seg[ind] = arr[low]; 
            return; 
        }
        int mid = low + (high - low) / 2;
        build(ind * 2 + 1, low, mid, arr);
        build(ind * 2 + 2, mid + 1, high, arr);
        seg[ind] = seg[ind * 2 + 1] + seg[ind * 2 + 2];
    }


    // Time: O(1)
    void propagate(int ind, int low, int high) {
        int mid = low + (high - low) / 2;
        int lc = ind * 2 + 1, rc = ind * 2 + 2;
        seg[lc] += lazy[ind] * (mid - low + 1);
        lazy[lc] += lazy[ind];

        seg[rc] += lazy[ind] * (high - mid);
        lazy[rc] += lazy[ind];

        lazy[ind] = 0;
    }

    // Time: O(log n)
    void update_range(int l, int r, ll val) { update_range(0, 0, n - 1, l, r, val); }
    void update_range(int ind, int low, int high, int l, int r, ll val) { 
        if (l > high || r < low) return;
        if (low >= l && high <= r)
        {
            seg[ind] += val * (high - low + 1);
            lazy[ind] += val;
            return;
        }

        if (lazy[ind] != 0) propagate(ind, low, high);

        int mid = low + (high - low) / 2;
        update_range(ind * 2 + 1, low, mid, l, r, val);
        update_range(ind * 2 + 2, mid + 1, high, l, r, val);
        seg[ind] = seg[ind * 2 + 1] + seg[ind * 2 + 2];
    }


    // Time: O(log n)
    ll query(int l, int r) { return query(0, 0, n - 1, l, r); }
    ll query(int ind, int low, int high, int l, int r) { // anche query modifica il segment tree
        if (l > high || r < low) return 0;
        if (low >= l && high <= r) return seg[ind];

        if (lazy[ind] != 0) propagate(ind, low, high);

        int mid = low + (high - low) / 2;
        ll left = query(ind * 2 + 1, low, mid, l, r);
        ll right = query(ind * 2 + 2, mid + 1, high, l, r);
        return left + right;
    }    
} ;




// CSES Range Update Queries
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    vector<int> arr(n); for (int i = 0; i < n; i++) cin >> arr[i];
    SegmentTree seg_tree(arr);

    while (q--)
    {
        int op; cin >> op;
        if (op == 1) // update
        {
            int a, b, u; cin >> a >> b >> u;
            seg_tree.update_range(--a, --b, u);
        }
        else if (op == 2) // query
        {
            int k; cin >> k;
            k--;
            cout << seg_tree.query(k, k) << '\n';
        }
    }
    
} // main