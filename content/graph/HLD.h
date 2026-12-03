/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
template <bool VALS_EDGES = false>
struct HLD {
    using T = long long;
    static constexpr T ID = -4e18; // Identity: 0 for sum, -4e18 for max
    static T merge(T a, T b) { return max(a,b); } // Operation: a + b, max(a, b), etc.

    int n, timer = 0;
    vector<vector<int>> adj;
    vector<int> sz, par, dep, head, in;
    vector<T> seg;

    HLD(int n) : n(n), adj(n), sz(n), par(n), dep(n), head(n), in(n), seg(2 * n, ID) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs_sz(int u, int p) {
        par[u] = p;
        sz[u] = 1;
        if (!adj[u].empty() && adj[u][0] == p) swap(adj[u][0], adj[u].back());
        for (int &v : adj[u]) {
            if (v == p) continue;
            dep[v] = dep[u] + 1;
            dfs_sz(v, u);
            sz[u] += sz[v];
            if (sz[v] > sz[adj[u][0]]) swap(v, adj[u][0]);
        }
    }

    void dfs_hld(int u, int p) {
        in[u] = timer++;
        for (int v : adj[u]) {
            if (v == p) continue;
            head[v] = (v == adj[u][0] ? head[u] : v);
            dfs_hld(v, u);
        }
    }

    void build(int root = 0) {
        head[root] = root;
        dfs_sz(root, -1);
        dfs_hld(root, -1);
    }

    // Iterative Segment Tree: point set & half-open range query [l, r)
    void seg_set(int p, T val) {
        for (seg[p += n] = val; p >>= 1;) seg[p] = merge(seg[p << 1], seg[p << 1 | 1]);
    }

    T seg_query(int l, int r) const {
        T res = ID;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = merge(res, seg[l++]);
            if (r & 1) res = merge(res, seg[--r]);
        }
        return res;
    }

    void update_node(int u, T val) { seg_set(in[u], val); }

    void update_edge(int u, int v, T val) {
        seg_set(in[dep[u] > dep[v] ? u : v], val);
    }

    T query_path(int u, int v) const {
        T res = ID;
        for (; head[u] != head[v]; v = par[head[v]]) {
            if (dep[head[u]] > dep[head[v]]) swap(u, v);
            res = merge(res, seg_query(in[head[v]], in[v] + 1));
        }
        if (dep[u] > dep[v]) swap(u, v);
        return merge(res, seg_query(in[u] + VALS_EDGES, in[v] + 1));
    }

    T query_subtree(int u) const {
        return seg_query(in[u] + VALS_EDGES, in[u] + sz[u]);
    }

    int lca(int u, int v) const {
        for (; head[u] != head[v]; v = par[head[v]])
            if (dep[head[u]] > dep[head[v]]) swap(u, v);
        return dep[u] < dep[v] ? u : v;
    }
};