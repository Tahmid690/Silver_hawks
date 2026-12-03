/**
 * Author: chilli, adapted
 * Date: 2026-12-02
 * License: CC0
 * Source: KACTL Dinic & GomoryHu
 * Description: Max flow (0-indexed). Pass rcap=c for undirected edges.
 * Set scale=true for strict $O(VE\log U)$ capacity scaling.
 * Use e.flow() for edge flow, leftOfMinCut(a) for S-side of min-cut,
 * reset() to clear flow, gomoryHu() for all-pairs min-cut tree (undirected).
 * Time: $O(V^2E)$, $O(E\sqrt{V})$ unit cap, $O(VE\log U)$ with scaling
 * Status: Stress-tested
 */
struct Dinic {
	struct Edge {
		int to, rev; ll c, oc;
		ll flow() { return max(oc - c, 0LL); }
	};
	vi lvl, ptr, q;
	vector<vector<Edge>> adj;
	ll max_c = 0;
	Dinic(int n) : lvl(n), ptr(n), q(n), adj(n) {}
	void addEdge(int a, int b, ll c, ll rcap = 0) {
		if (a == b) return;
		max_c = max({max_c, c, rcap});
		adj[a].push_back({b, sz(adj[b]), c, c});
		adj[b].push_back({a, sz(adj[a]) - 1, rcap, rcap});
	}
	ll dfs(int v, int t, ll f, ll lim) {
		if (v == t || !f) return f;
		for (int& i = ptr[v]; i < sz(adj[v]); i++) {
			Edge& e = adj[v][i];
			if (lvl[e.to] == lvl[v] + 1 && e.c >= lim)
				if (ll p = dfs(e.to, t, min(f, e.c), lim))
					return e.c -= p, adj[e.to][e.rev].c += p, p;
		}
		return lvl[v] = 0;
	}
	ll calc(int s, int t, bool scale = false) {
		ll flow = 0; q[0] = s;
		ll lim = scale && max_c
			? 1LL << (63 - __builtin_clzll(max_c)) : 1;
		for (; lim; lim >>= 1) while (1) {
			fill(all(lvl), 0); fill(all(ptr), 0);
			int qi = 0, qe = lvl[s] = 1;
			while (qi < qe && !lvl[t]) {
				int v = q[qi++];
				for (Edge& e : adj[v])
					if (!lvl[e.to] && e.c >= lim)
						q[qe++] = e.to, lvl[e.to] = lvl[v] + 1;
			}
			if (!lvl[t]) break;
			while (ll p = dfs(s, t, LLONG_MAX, lim)) flow += p;
		}
		return flow;
	}
	bool leftOfMinCut(int a) { return lvl[a] != 0; }
	void reset() {
		for (auto& v : adj) for (auto& e : v) e.c = e.oc;
	}
	vector<array<ll, 3>> gomoryHu() { // undirected edges only!
		int n = sz(q); vector<array<ll, 3>> tree; vi par(n);
		rep(i,1,n) {
			reset(); tree.push_back({i, par[i], calc(i, par[i])});
			rep(j,i+1,n)
				if (par[j] == par[i] && leftOfMinCut(j)) par[j] = i;
		}
		return tree;
	}
};
