/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
using ll = long long;
using pll = pair<ll, int>;
const ll INF = 4e18;

vector<ll> dijkstra(int n, int src, const vector<vector<pair<int, int>>>& g) {
    vector<ll> dist(n + 1, INF);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    pq.emplace(dist[src] = 0, src);
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : g[u]) {
            if (d + w < dist[v]) {
                pq.emplace(dist[v] = d + w, v);
            }
        }
    }
    return dist;
}