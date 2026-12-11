/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */

struct RollbackDSU {
    vector<int> p;
    vector<pair<int, int>> st;
    int comps;

    RollbackDSU(int n) : p(n, -1), comps(n) {}

    int find(int x) const {
        while (p[x] >= 0) x = p[x];
        return x;
    }

    int size(int x) const { return -p[find(x)]; }
    int snap() const { return st.size(); }

    bool unite(int u, int v) {
        u = find(u); v = find(v);
        if (u == v) return false;
        if (p[u] > p[v]) swap(u, v);
        st.emplace_back(v, p[v]);
        p[u] += p[v];
        p[v] = u;
        comps--;
        return true;
    }

    void rollback(int s) {
        while ((int)st.size() > s) {
            auto [v, pv] = st.back(); st.pop_back();
            p[p[v]] -= pv;
            p[v] = pv;
            comps++;
        }
    }
};
