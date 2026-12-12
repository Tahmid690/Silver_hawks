/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: 
 * Time: 
 * Status: 
 */
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

const int MAXN = 3e5 + 5;

struct Node {
    Node *l, *r;
    uint32_t prio;
    int sz;
    ll val, sum, add;
    bool rev;
};

Node pool[MAXN];
int ptr = 0;

Node* make(ll v) {
    pool[ptr] = {0, 0, (uint32_t)rng(), 1, v, v, 0, false};
    return &pool[ptr++];
}

int sz(Node* t) { return t ? t->sz : 0; }
ll sum(Node* t) { return t ? t->sum : 0; }

// --- 1. LAZY APPLY & PUSH ---
void apply_rev(Node* t) {
    if (!t) return;
    t->rev ^= 1;
    swap(t->l, t->r);
    // If non-commutative, swap directional fields here (e.g. pref/suff, h_fwd/h_rev)
}

void apply_add(Node* t, ll v) {
    if (!t) return;
    t->val += v;
    t->sum += v * t->sz;
    t->add += v;
}

void push(Node* t) {
    if (!t) return;
    if (t->rev) { apply_rev(t->l); apply_rev(t->r); t->rev = false; }
    if (t->add) { apply_add(t->l, t->add); apply_add(t->r, t->add); t->add = 0; }
}

// --- 2. PULL (3-WAY COMBINE: left + self + right) ---
void pull(Node* t) {
    if (!t) return;
    t->sz = 1 + sz(t->l) + sz(t->r);
    t->sum = t->val + sum(t->l) + sum(t->r);
}

// --- 3. CORE PRIMITIVES ---
// l = first k elements [0, k), r = remaining [k, n)
void split(Node* t, int k, Node*& l, Node*& r) {
    if (!t) { l = r = 0; return; }
    push(t);
    if (sz(t->l) >= k) split(t->l, k, l, t->l), r = t;
    else split(t->r, k - sz(t->l) - 1, t->r, r), l = t;
    pull(t);
}

Node* merge(Node* l, Node* r) {
    if (!l || !r) return l ? l : r;
    push(l); push(r);
    if (l->prio > r->prio) { l->r = merge(l->r, r); pull(l); return l; }
    r->l = merge(l, r->l); pull(r); return r;
}

// Isolates 0-indexed [l, r), runs fn(b), and merges back
template <class F>
void range(Node*& root, int l, int r, F fn) {
    Node *a, *b, *c;
    split(root, l, a, b);
    split(b, r - l, b, c);
    fn(b);
    root = merge(merge(a, b), c);
}

void print(Node* t) {
    if (!t) return;
    push(t);
    print(t->l);
    cout << (char)t->val;
    print(t->r);
}
//usage
range(root, a - 1, b, [](Node* u) { apply_rev(u); });
range(root, a - 1, b, [&](Node* u) { ans = sum(u); });