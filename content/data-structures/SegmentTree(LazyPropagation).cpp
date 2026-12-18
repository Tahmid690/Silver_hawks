/**
 * Author:
 * Date:
 * Description: Lazy Segment Tree (Range Set, Range Add, Range Sum). 1-indexed [1, n].
 * Time: O(N) build, O(log N) update/query.
 */
struct SegTree {
    struct Tag {
        ll set = 0, add = 0;
        bool has_set = false;
        bool empty() const { return !has_set && add == 0; }
    };

    int n;
    ll tr[4 * N];
    Tag lz[4 * N];

    // --- Edit only this block for different operations ---
    static constexpr ll ID = 0;
    ll merge(ll a, ll b) { return a + b; }

    void apply(int u, int l, int r, const Tag& t) {
        if (t.has_set) {
            tr[u] = (r - l + 1) * t.set;
            lz[u] = {t.set, 0, true};
        }
        if (t.add) {
            tr[u] += (r - l + 1) * t.add;
            lz[u].add += t.add;
        }
    }
    // -----------------------------------------------------

    void push(int u, int l, int r) {
        if (lz[u].empty()) return;
        int m = (l + r) >> 1;
        apply(u << 1, l, m, lz[u]);
        apply(u << 1 | 1, m + 1, r, lz[u]);
        lz[u] = Tag();
    }

    void build(int u, int l, int r, const ll* a) {
        lz[u] = Tag();
        if (l == r) { tr[u] = a ? a[l] : ID; return; }
        int m = (l + r) >> 1;
        build(u << 1, l, m, a);
        build(u << 1 | 1, m + 1, r, a);
        tr[u] = merge(tr[u << 1], tr[u << 1 | 1]);
    }

    void upd(int u, int l, int r, int ql, int qr, const Tag& t) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply(u, l, r, t); return; }
        push(u, l, r);
        int m = (l + r) >> 1;
        upd(u << 1, l, m, ql, qr, t);
        upd(u << 1 | 1, m + 1, r, ql, qr, t);
        tr[u] = merge(tr[u << 1], tr[u << 1 | 1]);
    }

    ll qry(int u, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return ID;
        if (ql <= l && r <= qr) return tr[u];
        push(u, l, r);
        int m = (l + r) >> 1;
        return merge(qry(u << 1, l, m, ql, qr), qry(u << 1 | 1, m + 1, r, ql, qr));
    }


    //sg.init(n, a) - works with a C-array ll a[N] or a 1-indexed vector<ll> a(n + 1) via a.data()).
    void init(int _n, const ll* a = nullptr) { n = _n; build(1, 1, n, a); }
    void range_set(int l, int r, ll v) { upd(1, 1, n, l, r, {v, 0, true}); }
    void range_add(int l, int r, ll v) { upd(1, 1, n, l, r, {0, v, false}); }
    ll query(int l, int r) { return qry(1, 1, n, l, r); }
} sg;
//Usage
sg.init(n, a);          // or sg.init(n) to zero-initialize (safe for multi-test)
sg.range_set(l, r, 0);  // works cleanly even for 0
sg.range_add(l, r, 5);
ll ans = sg.query(l, r);

//Range maximize - min,max query
static constexpr ll INF = 4e18;
struct Node { ll mn = INF, mx = -INF; };
struct Tag {
    ll mx = -INF;
    bool empty() const { return mx == -INF; }
};

static constexpr Node ID = {INF, -INF};
Node merge(Node a, Node b) { return {min(a.mn, b.mn), max(a.mx, b.mx)}; }

void apply(int u, int l, int r, const Tag& t) {
    tr[u].mn = max(tr[u].mn, t.mx);
    tr[u].mx = max(tr[u].mx, t.mx);
    lz[u].mx = max(lz[u].mx, t.mx);
}