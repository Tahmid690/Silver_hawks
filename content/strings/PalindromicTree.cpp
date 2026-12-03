/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
 struct Eertree {
    static constexpr int A = 26;
    struct Node {
        int len = 0, link = 0, dep = 0, diff = 0, slink = 0;
        int cnt = 0, end_pos = 0; // end_pos is 1-indexed in s
        int nxt[A]{};
    };
    vector<Node> t;
    vector<int> s;
    int last, sep_id;

    Eertree(int max_n = 0) {
        t.reserve(max_n + 2);
        s.reserve(max_n + 1);
        init();
    }

    void init() {
        t.assign(2, Node{});
        t[0].len = -1; t[0].link = 0; // odd root
        t[1].len = 0;  t[1].link = 0; // even root
        s.assign(1, -1);              // sentinel
        last = 1;
        sep_id = -2;
    }

    int get_link(int u) const {
        int n = (int)s.size() - 1;
        while (s[n - t[u].len - 1] != s[n]) u = t[u].link;
        return u;
    }

    // Appends char c ('a'..'z'), returns node of longest palindromic suffix
    int add(char ch) {
        int c = ch - 'a';
        s.push_back(c);
        int cur = get_link(last);
        if (!t[cur].nxt[c]) {
            int v = (int)t.size();
            t.emplace_back();
            t[v].len = t[cur].len + 2;
            t[v].end_pos = (int)s.size() - 1;
            int lk = (t[v].len == 1) ? 1 : t[get_link(t[cur].link)].nxt[c];
            t[v].link = lk;
            t[v].dep = t[lk].dep + 1;
            t[v].diff = t[v].len - t[lk].len;
            t[v].slink = (t[v].diff == t[lk].diff) ? t[lk].slink : lk;
            t[cur].nxt[c] = v;
        }
        last = t[cur].nxt[c];
        t[last].cnt++;
        return last;
    }

    // Call between strings for multi-string problems
    void add_sep() { s.push_back(sep_id--); last = 1; }

    // Propagates occurrence counts up the link tree (call once after all adds)
    void build_cnt() {
        for (int v = (int)t.size() - 1; v >= 2; --v)
            t[t[v].link].cnt += t[v].cnt;
    }
};