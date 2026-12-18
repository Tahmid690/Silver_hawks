/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
struct SCC {
    int n, timer = 0, scc_cnt = 0;
    vector<vector<int>> adj;
    vector<int> tin, low, comp, st;

    SCC(int n) : n(n), adj(n), tin(n, -1), low(n), comp(n, -1) {
        st.reserve(n);
    }

    void add_edge(int u, int v) { adj[u].push_back(v); }

    void dfs(int u) {
        tin[u] = low[u] = timer++;
        st.push_back(u);
        for (int v : adj[u]) {
            if (tin[v] == -1) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (comp[v] == -1) {
                low[u] = min(low[u], tin[v]);
            }
        }
        if (low[u] == tin[u]) {
            while (true) {
                int v = st.back();
                st.pop_back();
                comp[v] = scc_cnt;
                if (v == u) break;
            }
            scc_cnt++;
        }
    }

    void run() {
        for (int i = 0; i < n; i++)
            if (tin[i] == -1) dfs(i);
        // Reverse IDs for forward topological order (u -> v implies comp[u] < comp[v])
        for (int &c : comp) c = scc_cnt - 1 - c;
    }

    vector<vector<int>> build_dag() {
        vector<vector<int>> dag(scc_cnt);
        for (int u = 0; u < n; u++)
            for (int v : adj[u])
                if (comp[u] != comp[v])
                    dag[comp[u]].push_back(comp[v]);
        for (auto &g : dag) {
            sort(g.begin(), g.end());
            g.erase(unique(g.begin(), g.end()), g.end());
        }
        return dag;
    }
};
//USAGE
scc.run();
vector<vector<int>> groups(scc.scc_cnt);
for (int i = 0; i < n; i++) groups[scc.comp[i]].push_back(i);
