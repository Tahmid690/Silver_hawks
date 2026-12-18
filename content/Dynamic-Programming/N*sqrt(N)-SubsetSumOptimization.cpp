/**
 * Author:
 * Date:
 * Description: Bounded Subset Sum via pair-merging + auto-sized std::bitset.
 * Safe for multi-test cases (shrinks bitset to smallest power of 2 > lim).
 * Time: O(lim * sqrt(S) / 64), Space: O(lim)
 */
const int MAXS = 1e6 + 5;

struct SubsetSum {
    int lim = 0;
    vector<int> cnt;

    void init(int _lim) {
        lim = _lim;
        cnt.assign(lim + 1, 0);
    }

    // Add f copies of value v (safe for huge f; ignores v <= 0 or v > lim)
    void add(int v, long long f = 1) {
        if (v <= 0 || v > lim || f <= 0) return;
        cnt[v] += (int)min<long long>(lim / v - cnt[v], f);
    }

    template <int LEN = 1, class F>
    static void run_bs(const vector<pair<int, int>>& items, int lim, F&& fn) {
        if constexpr (LEN < MAXS) {
            if (lim >= LEN) {
                constexpr int NEXT = (2LL * LEN < MAXS) ? int(2LL * LEN) : MAXS;
                run_bs<NEXT>(items, lim, forward<F>(fn));
                return;
            }
        }
        bitset<LEN> dp;
        dp[0] = 1;
        for (auto [v, c] : items)
            while (c--) dp |= (dp << v);
        fn(dp);
    }

    template <class F>
    void solve(F&& fn) {
        vector<pair<int, int>> items;
        for (int v = 1; v <= lim; ++v) {
            if (cnt[v] >= 3) {
                int take = (cnt[v] - 1) >> 1;
                cnt[v] -= take << 1;
                if (2LL * v <= lim) cnt[2 * v] = min(lim / (2 * v), cnt[2 * v] + take);
            }
            if (cnt[v]) items.push_back({v, cnt[v]});
        }
        run_bs(items, lim, forward<F>(fn));
    }
} ss;

// solves CSES Money Sums
int main() {
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x, sum += x;

    ss.init(sum);
    for (int x : a) ss.add(x);

    ss.solve([&](const auto& dp) {
        vector<int> ans;
        for (int s = 1; s <= sum; ++s)
            if (dp[s]) ans.push_back(s);

        cout << ans.size() << '\n';
        for (int x : ans) cout << x << ' ';
        cout << '\n';
    });
}