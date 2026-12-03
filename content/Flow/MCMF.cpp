/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
// Time: O(F * E log V) where F = min(maxFlow, maxf); + O(VE) SPFA once
struct MCMF {
    static constexpr ll INF = LLONG_MAX / 4;
    struct Edge {
        int to, rev; ll c, oc, cost;
        ll flow() { return max(oc - c, 0LL); }
    };
    int n; bool neg = false;
    vector<vector<Edge>> adj;
    vector<ll> dist, pi;
    vector<pair<int, int>> par;
    MCMF(int n) : n(n), adj(n), dist(n), pi(n), par(n) {}
    int addEdge(int a, int b, ll c, ll cost) {
        if (a == b) return -1;
        if (cost < 0) neg = true;
        adj[a].push_back({b, sz(adj[b]), c, c, cost});
        adj[b].push_back({a, sz(adj[a]) - 1, 0, 0, -cost});
        return sz(adj[a]) - 1;
    }
    void setpi(int s) { // SPFA for initial potentials
        fill(all(pi), INF); pi[s] = 0;
        vi inQ(n); queue<int> q; q.push(s); inQ[s] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop(); inQ[u] = 0;
            for (Edge& e : adj[u])
                if (e.c && pi[u] + e.cost < pi[e.to]) {
                    pi[e.to] = pi[u] + e.cost;
                    if (!inQ[e.to]) q.push(e.to), inQ[e.to] = 1;
                }
        }
    }
    bool path(int s, int t) {
        fill(all(dist), INF); dist[s] = 0;
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d != dist[u]) continue;
            rep(i, 0, sz(adj[u])) {
                Edge& e = adj[u][i];
                if (e.c) {
                    ll nd = d + e.cost + pi[u] - pi[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd; par[e.to] = {u, i};
                        pq.push({nd, e.to});
                    }
                }
            }
        }
        rep(i, 0, n) if (dist[i] < INF) pi[i] += dist[i];
        return dist[t] < INF;
    }
    pair<ll, ll> calc(int s, int t, ll maxf = INF, bool minCost = false) {
        if (neg) setpi(s), neg = false;
        ll totFlow = 0, totCost = 0;
        while (totFlow < maxf && path(s, t)) {
            if (minCost && pi[t] >= 0) break;
            ll f = maxf - totFlow;
            for (int v = t; v != s; v = par[v].first)
                f = min(f, adj[par[v].first][par[v].second].c);
            totFlow += f; totCost += f * pi[t];
            for (int v = t; v != s; v = par[v].first) {
                Edge& e = adj[par[v].first][par[v].second];
                e.c -= f; adj[v][e.rev].c += f;
            }
        }
        return {totFlow, totCost};
    }
    void reset() {
        fill(all(pi), 0); neg = false;
        for (auto& v : adj) for (auto& e : v) {
            e.c = e.oc;
            if (e.oc && e.cost < 0) neg = true;
        }
    }
};
