#include <bits/stdc++.h>
using namespace std;

class DSU {
private:
    vector<int> rank;
    vector<int> parent;
    
public:
    DSU(int n) {
        rank.assign(n,1);
        parent.resize(n);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int node) { // Path Halving
        while (node != parent[node]) 
        {
            parent[node] = parent[parent[node]];
            node = parent[node];
        }
        return node;
    }

    bool unite(int u, int v) {
        int p1 = find(u), p2 = find(v);
        if (p1 == p2)
            return false;

        if (rank[p1] >= rank[p2])
        {
            rank[p1] += rank[p2];
            parent[p2] = p1;
        }
        else
        {
            rank[p2] += rank[p1];
            parent[p1] = p2;
        }
        return true;
    }

    bool connected(int u, int v) {
        return find(u) == find(v);
    }
};

// AtCoder Library Practice Contest
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    DSU dsu(N);
    while (Q--) {
        int t, u, v;
        cin >> t >> u >> v;
        if (t == 0)
            dsu.unite(u, v);
        else
            cout << dsu.connected(u, v) << '\n';
    }
}