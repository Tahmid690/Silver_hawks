/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
// 0-indexed undirected graph; handles parallel edges & self-loops.
// Time: O(V + E)
struct LowLink {
    int n, m = 0, timer = 0;
    vector<vector<pair<int, int>>> adj; // {to, edge_id}
    vector<int> tin, low, is_art, is_bridge;
    vector<pair<int, int>> bridges;

    LowLink(int n = 0) : n(n), adj(n) {}

    int add_edge(int u, int v) {
        adj[u].push_back({v, m});
        adj[v].push_back({u, m});
        return m++;
    }

    void dfs(int u, int pe) {
        tin[u] = low[u] = ++timer;
        int ch = 0;
        for (auto [v, id] : adj[u]) {
            if (id == pe) continue;
            if (!tin[v]) {
                ch++;
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) { is_bridge[id] = 1; bridges.push_back({u, v}); }
                if (pe != -1 && low[v] >= tin[u]) is_art[u] = 1;
            } else {
                low[u] = min(low[u], tin[v]);
            }
        }
        if (pe == -1 && ch > 1) is_art[u] = 1;
    }

    void run() {
        timer = 0;
        tin.assign(n, 0); low.assign(n, 0);
        is_art.assign(n, 0); is_bridge.assign(m, 0);
        bridges.clear();
        for (int i = 0; i < n; i++) if (!tin[i]) dfs(i, -1);
    }
};
//Usage
g.run();
// Articulation points: all i where g.is_art[i] == 1
// Bridges (as pairs): g.bridges
// Bridges (by input index): all id where g.is_bridge[id] == 1