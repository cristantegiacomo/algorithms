#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll INF = 1e18;

struct Edge {
    int u, v;
    ll w;
};


// Time:  O(n * m)
// Space: O(n + m)
bool bellman_ford(int n, int start, const vector<Edge>& edges, vector<ll>& dist) {
    dist.assign(n + 1, INF);
    dist[start] = 0;

    for (int i = 0; i < n - 1; i++) {
        bool updated = false;
        for (const auto& [u, v, w] : edges) {
            if (dist[u] < INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }
        if (!updated) break;
    }

    // rilevazione ciclo negativo
    for (const auto& [u, v, w] : edges) {
        if (dist[u] < INF && dist[u] + w < dist[v]) {
            return false;
        }
    }

    return true;
}



// Variante con adj (no edge tupla) e maximum path:
/*
vector<vector<pair<int, ll>>> adj(n + 1);
for (int i = 0; i < m; i++)
{
    int a, b, x; cin >> a >> b >> x;
    adj[a].push_back({b, x});
}

vector<ll> dist(n + 1, -INF);
dist[1] = 0;
for (int i = 0; i < n - 1; i++)
{
    bool updated = false;
    for (int u = 1; u <= n; u++)
    {
        if (dist[u] == -INF) continue;
        for (auto [v, w] : adj[u])
        {
            if (dist[u] + w > dist[v]) {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }
    }
    if (!updated) break;
}

// rilevazione ciclo positivo
for (int u = 1; u <= n; u++) {
    if (dist[u] == -INF) continue;
    for (auto [v, w] : adj[u]) {
        if (dist[u] + w > dist[v]) {
            return false;
        }
    }
}
*/