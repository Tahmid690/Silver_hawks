/**
 * Author: Emil Lenngren, Simon Lindholm
 * Date: 2011-11-29
 * License: CC0
 * Source: folklore
 * Description: Calculates a valid assignment to boolean variables a, b, c,... to a 2-SAT problem,
 * so that an expression of the type $(a||b)\&\&(!a||c)\&\&(d||!b)\&\&...$
 * becomes true, or reports that it is unsatisfiable.
 * Negated variables are represented by bit-inversions (\texttt{\tilde{}x}).
 * Usage:
 *  TwoSat ts(number of boolean variables);
 *  ts.either(0, \tilde3); // Var 0 is true or var 3 is false
 *  ts.setValue(2); // Var 2 is true
 *  ts.atMostOne({0,\tilde1,2}); // <= 1 of vars 0, \tilde1 and 2 are true
 *  ts.solve(); // Returns true iff it is solvable
 *  ts.values[0..N-1] holds the assigned values to the vars
 * Time: O(N+E), where N is the number of boolean variables, and E is the number of clauses.
 * Status: stress-tested
 */
// 0-indexed variables [0..n-1]; negate variable x with ~x.
// Time: O(N + M) where N = vars, M = clauses.
struct TwoSat {
    int n, timer = 0;
    vector<vector<int>> adj;
    vector<int> val, tin, comp, st;
    TwoSat(int n = 0) : n(n), adj(2 * n) {}

    int add_var() { adj.emplace_back(); adj.emplace_back(); return n++; }
    void either(int a, int b) {
        a = max(2 * a, -1 - 2 * a); b = max(2 * b, -1 - 2 * b);
        adj[a].push_back(b ^ 1); adj[b].push_back(a ^ 1);
    }
    void set_val(int a) { either(a, a); }
    void implies(int a, int b) { either(~a, b); }
    void add_nand(int a, int b) { either(~a, ~b); }
    void add_xor(int a, int b) { either(a, b); either(~a, ~b); }
    void add_eq(int a, int b) { either(a, ~b); either(~a, b); }

    void at_most_one(const vector<int>& li) {
        if (li.size() <= 1) return;
        int cur = ~li[0];
        for (size_t i = 2; i < li.size(); i++) {
            int nxt = add_var();
            either(cur, ~li[i]); either(cur, nxt); either(~li[i], nxt);
            cur = ~nxt;
        }
        either(cur, ~li[1]);
    }

    int dfs(int u) {
        int low = tin[u] = ++timer, x; st.push_back(u);
        for (int v : adj[u]) if (!comp[v])
            low = min(low, tin[v] ? tin[v] : dfs(v));
        if (low == tin[u]) do {
            x = st.back(); st.pop_back(); comp[x] = low;
            if (val[x >> 1] == -1) val[x >> 1] = x & 1;
        } while (x != u);
        return tin[u] = low;
    }

    bool solve() {
        timer = 0; val.assign(n, -1); tin.assign(2 * n, 0); comp = tin; st.clear();
        for (int i = 0; i < 2 * n; i++) if (!comp[i]) dfs(i);
        for (int i = 0; i < n; i++) if (comp[2 * i] == comp[2 * i + 1]) return false;
        return true;
    }
};