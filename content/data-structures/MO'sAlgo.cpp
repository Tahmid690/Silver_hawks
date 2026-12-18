/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
struct query{
  int l, r, id;
} q[maxn];
const int k = 320; 
bool cmp(query &a, query &b) {
  int block_a = a.l / k, block_b = b.l / k;
  if(block_a == block_b) return a.r < b.r;
  return block_a < block_b;
}
int l = 0, r = -1, sum = 0, ans[maxn];
void add(int x) { sum += a[x]; }
void remove(int x) { sum -= a[x]; }
int main() {
  for(int i = 0; i < Q; i++) {
    cin >> q[i].l >> q[i].r;
    q[i].id = i;
  }
  sort(q, q+Q, cmp);
  for(int i = 0; i < Q; i++) {
    while(l > q[i].l) add(--l);
    while(r < q[i].r) add(++r);
    while(l < q[i].l) remove(l++);
    while(r > q[i].r) remove(r--);
    ans[q[i].id] = sum;
  }
}
//Hilbert
struct Mo {
    struct Query {
        int l, r, id;
        int64_t ord;
        bool operator<(const Query& o) const { return ord < o.ord; }
    };

    int n, k;
    vector<Query> qs;

    // --- Edit only this block per problem ---
    // Example: count distinct elements (values in [0, maxV])
    const int* a;
    vector<int> cnt;
    ll cur = 0;

    void init_state(const int* _a, int maxV) {
        a = _a;
        cnt.assign(maxV + 1, 0);
        cur = 0;
    }
    inline void add(int idx) {
        if (++cnt[a[idx]] == 1) cur++;
    }
    inline void rem(int idx) {
        if (--cnt[a[idx]] == 0) cur--;
    }
    inline ll get_ans() const { return cur; }
    // ----------------------------------------

    Mo(int _n) : n(_n), k(0) {
        while ((1 << k) <= n) k++;
    }

    static inline int64_t hilbert(int x, int y, int p, int rot = 0) {
        if (p == 0) return 0;
        int h = 1 << (p - 1);
        int seg = (x < h) ? ((y < h) ? 0 : 3) : ((y < h) ? 1 : 2);
        seg = (seg + rot) & 3;
        static constexpr int d[4] = {3, 0, 0, 1};
        int64_t sub = int64_t(1) << (2 * p - 2);
        int64_t ans = seg * sub;
        int64_t add = hilbert(x & (h - 1), y & (h - 1), p - 1, (rot + d[seg]) & 3);
        return ans + ((seg == 1 || seg == 2) ? add : (sub - add - 1));
    }

    void add_query(int l, int r) {
        qs.push_back({l, r, (int)qs.size(), hilbert(l, r, k)});
    }

    vector<ll> solve() {
        if (qs.empty()) return {};
        sort(qs.begin(), qs.end());
        vector<ll> res(qs.size());
        int cl = qs[0].l, cr = qs[0].l - 1;
        for (const auto& q : qs) {
            while (cl > q.l) add(--cl);
            while (cr < q.r) add(++cr);
            while (cl < q.l) rem(cl++);
            while (cr > q.r) rem(cr--);
            res[q.id] = get_ans();
        }
        return res;
    }
};
//usage
Mo mo(n);
mo.init_state(a.data(), (int)vals.size());
mo.add_query(l - 1, r - 1);
for (ll ans : mo.solve()) cout << ans << '\n';
