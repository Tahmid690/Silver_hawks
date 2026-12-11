/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */

const int MAXN = 8000005; // ~ 4 * Q * log2(R - L + 1)
int lc[MAXN], rc[MAXN], tot = 0;
long long val[MAXN], lazy[MAXN];

inline void apply(int &u, long long l, long long r, long long v) {
    if (!u) u = ++tot;
    val[u] += v * (r - l + 1);
    lazy[u] += v;
}

inline void push(int u, long long l, long long r) {
    if (!lazy[u]) return;
    long long m = l + (r - l) / 2;
    apply(lc[u], l, m, lazy[u]);
    apply(rc[u], m + 1, r, lazy[u]);
    lazy[u] = 0;
}

void update(int &u, long long l, long long r, long long ql, long long qr, long long v) {
    if (!u) u = ++tot;
    if (ql <= l && r <= qr) { apply(u, l, r, v); return; }
    push(u, l, r);
    long long m = l + (r - l) / 2;
    if (ql <= m) update(lc[u], l, m, ql, qr, v);
    if (qr > m)  update(rc[u], m + 1, r, ql, qr, v);
    val[u] = val[lc[u]] + val[rc[u]];
}

long long query(int u, long long l, long long r, long long ql, long long qr) {
    if (!u) return 0;
    if (ql <= l && r <= qr) return val[u];
    push(u, l, r);
    long long m = l + (r - l) / 2, res = 0;
    if (ql <= m) res += query(lc[u], l, m, ql, qr);
    if (qr > m)  res += query(rc[u], m + 1, r, ql, qr);
    return res;
}
//usage
const int L = 1, R = 1000000005;
int root = 0;
update(root, L, R, p[i], p[i], 1);
query(root, L, R, a, b);