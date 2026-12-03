/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
struct WaveletTree {
    int n, lg;
    vector<ll> vals, tot;
    vector<vi> pref;
    vector<vector<ll>> psum;

    WaveletTree(const vector<ll>& a) : n(sz(a)), vals(a), tot(n + 1) {
        rep(i, 0, n) tot[i + 1] = tot[i] + a[i];
        sort(all(vals)); vals.erase(unique(all(vals)), vals.end());
        lg = sz(vals) <= 1 ? 1 : 32 - __builtin_clz(sz(vals) - 1);
        pref.assign(lg, vi(n + 1));
        psum.assign(lg, vector<ll>(n + 1));
        vi v(n), nxt(n);
        rep(i, 0, n) v[i] = lower_bound(all(vals), a[i]) - vals.begin();
        for (int d = lg - 1; d >= 0; d--) {
            rep(i, 0, n) {
                bool z = !(v[i] >> d & 1);
                pref[d][i + 1] = pref[d][i] + z;
                psum[d][i + 1] = psum[d][i] + (z ? vals[v[i]] : 0);
            }
            int z = 0, o = pref[d][n];
            rep(i, 0, n) ((v[i] >> d & 1) ? nxt[o++] : nxt[z++]) = v[i];
            v.swap(nxt);
        }
    }
    ll kth(int l, int r, int k) {
        int res = 0;
        for (int d = lg - 1; d >= 0; d--) {
            int z0 = pref[d][l], z1 = pref[d][r], cnt0 = z1 - z0;
            if (k < cnt0) l = z0, r = z1;
            else k -= cnt0, res |= 1 << d, l += pref[d][n] - z0, r += pref[d][n] - z1;
        }
        return vals[res];
    }
    int count_lt(int l, int r, ll x) {
        if (l >= r) return 0;
        int k = lower_bound(all(vals), x) - vals.begin(), ans = 0;
        if (k == 0) return 0;
        if (k == sz(vals)) return r - l;
        for (int d = lg - 1; d >= 0; d--) {
            int z0 = pref[d][l], z1 = pref[d][r];
            if (k >> d & 1) ans += z1 - z0, l += pref[d][n] - z0, r += pref[d][n] - z1;
            else l = z0, r = z1;
        }
        return ans;
    }
    int count_eq(int l, int r, ll x) {
        if (l >= r) return 0;
        int k = lower_bound(all(vals), x) - vals.begin();
        if (k == sz(vals) || vals[k] != x) return 0;
        for (int d = lg - 1; d >= 0; d--) {
            int z0 = pref[d][l], z1 = pref[d][r];
            if (k >> d & 1) l += pref[d][n] - z0, r += pref[d][n] - z1;
            else l = z0, r = z1;
        }
        return r - l;
    }
    int range_freq(int l, int r, ll lo, ll hi) {
        return lo >= hi ? 0 : count_lt(l, r, hi) - count_lt(l, r, lo);
    }
    ll sum_lt(int l, int r, ll x) {
        if (l >= r) return 0;
        int k = lower_bound(all(vals), x) - vals.begin();
        if (k == 0) return 0;
        if (k == sz(vals)) return tot[r] - tot[l];
        ll ans = 0;
        for (int d = lg - 1; d >= 0; d--) {
            int z0 = pref[d][l], z1 = pref[d][r];
            if (k >> d & 1) ans += psum[d][r] - psum[d][l], l += pref[d][n] - z0, r += pref[d][n] - z1;
            else l = z0, r = z1;
        }
        return ans;
    }
    ll range_sum(int l, int r, ll lo, ll hi) {
        return lo >= hi ? 0 : sum_lt(l, r, hi) - sum_lt(l, r, lo);
    }
    ll sum_kth(int l, int r, int k) {
        if (k <= 0 || l >= r) return 0;
        if (k >= r - l) return tot[r] - tot[l];
        ll ans = 0; int res = 0;
        for (int d = lg - 1; d >= 0; d--) {
            int z0 = pref[d][l], z1 = pref[d][r], cnt0 = z1 - z0;
            if (k < cnt0) l = z0, r = z1;
            else ans += psum[d][r] - psum[d][l], k -= cnt0, res |= 1 << d, l += pref[d][n] - z0, r += pref[d][n] - z1;
        }
        return ans + 1LL * k * vals[res];
    }
    ll prev(int l, int r, ll x) {
        int c = count_lt(l, r, x);
        return c ? kth(l, r, c - 1) : LLONG_MIN;
    }
    ll next(int l, int r, ll x) {
        int c = count_lt(l, r, x);
        return c < r - l ? kth(l, r, c) : LLONG_MAX;
    }
    void swap_adj(int i) {
        tot[i + 1] = tot[i] + tot[i + 2] - tot[i + 1];
        for (int d = lg - 1; d >= 0; d--) {
            int z0 = pref[d][i + 1] - pref[d][i], z1 = pref[d][i + 2] - pref[d][i + 1];
            if (z0 == z1) {
                if (z0) psum[d][i + 1] = psum[d][i] + (psum[d][i + 2] - psum[d][i + 1]), i = pref[d][i];
                else i += pref[d][n] - pref[d][i];
            } else {
                if (z0) pref[d][i + 1]--, psum[d][i + 1] = psum[d][i];
                else pref[d][i + 1]++, psum[d][i + 1] = psum[d][i + 2];
                break;
            }
        }
    }
};
