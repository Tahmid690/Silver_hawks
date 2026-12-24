/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
// src >= 0 : Shortest paths & reachable negative cycles from `src`
// src = -1 : Virtual super-source (all dist = 0) to detect ANY negative cycle
// dist[v] ==  INF : v is unreachable from src
// dist[v] == -INF : v is affected by (reachable from) a negative cycle
struct Edge {
    int u, v;
    ll w;
};
tuple<vector<ll>, vector<int>, int> bellman_ford(int n, int src, const vector<Edge>& edges) {
    vector<ll> dist(n + 1, src == -1 ? 0 : INF);
    vector<int> par(n + 1, -1);
    if (src != -1) dist[src] = 0;
    int neg_node = -1;
    for (int i = 0; i < n; i++) {
        neg_node = -1;
        for (const auto& [u, v, w] : edges) {
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                par[v] = u;
                neg_node = v;
            }
        }
        if (neg_node == -1) return {dist, par, -1}; // Early exit: converged
    }
    for (int i = 0; i < n; i++) {
        bool updated = false;
        for (const auto& [u, v, w] : edges) {
            if (dist[u] != INF && dist[v] != -INF) {
                if (dist[u] == -INF || dist[u] + w < dist[v]) {
                    dist[v] = -INF;
                    updated = true;
                }
            }
        }
        if (!updated) break;
    }
    return {dist, par, neg_node};
}
// Reconstructs shortest path from `src` to `dst`.
// Call ONLY when src >= 0 and dist[dst] != INF && dist[dst] != -INF.
vector<int> get_path(int dst, const vector<int>& par) {
    vector<int> path;
    for (int v = dst; v != -1; v = par[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}
// Call ONLY when neg_node != -1, passing `neg_node` as `x`.
vector<int> get_neg_cycle(int n, int x, const vector<int>& par) {
    for (int i = 0; i < n; i++) x = par[x]; // Guaranteed to land inside the cycle
    vector<int> cycle;
    for (int v = x; ; v = par[v]) {
        cycle.push_back(v);
        if (v == x && cycle.size() > 1) break;
    }
    reverse(cycle.begin(), cycle.end());
    return cycle;
}