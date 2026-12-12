/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
 struct DSU {
    vector<int> par, sz;
    vector<long long> diff; // diff[v] = val[v] - val[par[v]]

    DSU(int n) : par(n + 1), sz(n + 1, 1), diff(n + 1, 0) {
        iota(par.begin(), par.end(), 0);
    }

    int find_set(int v) {
        if (v == par[v]) return v;
        int p = find_set(par[v]);
        diff[v] += diff[par[v]];
        return par[v] = p;
    }

    // Enforces val[b] - val[a] = d. Returns false on contradiction.
    bool union_sets(int a, int b, long long d = 0) {
        int pa = find_set(a), pb = find_set(b);
        if (pa == pb) return diff[b] - diff[a] == d;
        if (sz[pa] < sz[pb]) {
            swap(pa, pb);
            swap(a, b);
            d = -d;
        }
        par[pb] = pa;
        sz[pa] += sz[pb];
        diff[pb] = d + diff[a] - diff[b];
        return true;
    }

    bool same(int a, int b) { return find_set(a) == find_set(b); }

    // Returns val[b] - val[a] (call only when same(a, b) is true)
    long long get_diff(int a, int b) {
        find_set(a), find_set(b);
        return diff[b] - diff[a];
    }

    int get_sz(int v) { return sz[find_set(v)]; }
};