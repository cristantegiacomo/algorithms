#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr ll INF = 1e18;

// Time:  O(n + m log m)
// Space: O(n + m)
vector<ll> dijkstra(int start, const vector<vector<pair<int, ll>>>& adj) {
    int n = ssize(adj);
    vector<ll> dist(n, INF);
    dist[start] = 0;

    priority_queue<pair<ll, int>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        d = -d;

        if (d > dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({-dist[v], v});
            }
        }
    }

    return dist;
}



// CSES Shortest Routes I (directed graph)
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;

    vector<vector<pair<int, ll>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }

    vector<ll> dist = dijkstra(1, adj);

    for (int i = 1; i <= n; i++) 
        cout << dist[i] << ' ';

    return 0;
}