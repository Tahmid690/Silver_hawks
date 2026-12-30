/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 1-based dnc optimization
 * Time: 
 * Status: 
 */
vector<ll> dp_prev, dp_cur;
int curL = 1, curR = 0;
ll cur_cost = 0;
inline void add(int idx) { /* update cur_cost */ }
inline void rem(int idx) { /* update cur_cost */ }
inline ll cost(int l, int r) {
    while (curL > l) add(--curL);
    while (curR < r) add(++curR);
    while (curL < l) rem(curL++);
    while (curR > r) rem(curR--);
    return cur_cost;
}
void compute(int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    ll best_val = INF;
    int opt = optl;
    int hi = min(mid, optr);
    for (int j = optl; j <= hi; ++j) {
        if (dp_prev[j - 1] == INF) continue;
        ll val = dp_prev[j - 1] + cost(j, mid);
        if (val < best_val) {
            best_val = val;
            opt = j;
        }
    }
    dp_cur[mid] = best_val;
    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}
ll solve_dnc() {
    dp_prev.assign(n + 1, INF);
    dp_cur.assign(n + 1, INF);
    dp_prev[0] = 0;
    for (int layer = 1; layer <= k; ++layer) {
        fill(dp_cur.begin(), dp_cur.end(), INF);
        compute(layer, n, layer, n); // assumes non-empty segments
        dp_prev.swap(dp_cur);
    }
    return dp_prev[n];
}