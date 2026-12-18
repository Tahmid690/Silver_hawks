/**
 * Author: 
 * Date: 
 * License: 
 * Source: 
 * Description: XOR basis; basis[i] has top bit $i$, rank $r$, span has $2^r$ values.
 * Nonzero orig[i] = inputs forming a basis. represent: ids (given to insert) of inputs
 * XORing to $x$. kth: $k$-th smallest of span, $k < 2^r$. PosBasis, after inserting
 * $a_0..a_r$ (p = index): b[i] with pos $\ge l$ span $a_l..a_r$ (offline by $r$).
 * Time: O(64) per operation
 * Status: stress-tested against brute force
 */
typedef unsigned long long ull;
struct XorBasis {
	static const int BITS = 64;
	ull basis[BITS] = {}, orig[BITS] = {}, who[BITS] = {};
	int idx[BITS] = {}, r = 0; // who[i] bit j: uses orig[j]
	// min x^s over span, 0 iff x in span; max: same, no w
	ull minXor(ull x, ull* w = 0) {
		for (int i = BITS; i--;) if ((x ^ basis[i]) < x)
			{ x ^= basis[i]; if (w) *w ^= who[i]; }
		return x; }
	bool insert(ull x, int id = -1) { // false if in span
		ull w = 0, cur = minXor(x, &w);
		if (!cur) return false;
		int i = 63 - __builtin_clzll(cur);
		basis[i] = cur, orig[i] = x, idx[i] = id;
		who[i] = w ^ (1ULL << i), r++; return true; }
	bool represent(ull x, vi& res) { // false: not in span
		ull w = 0; res.clear();
		if (minXor(x, &w)) return false;
		rep(i,0,BITS) if (w >> i & 1) res.push_back(idx[i]);
		return true; }
	ull kth(ull k) { // pivot bits, high to low, spell k
		ull res = 0; int t = r;
		for (int i = BITS - 1; i >= 0; i--) if (basis[i])
			if ((res >> i & 1) != (k >> --t & 1)) res ^= basis[i];
		return res; }
};
struct PosBasis {
	ull b[64] = {}; int pos[64] = {};
	void insert(ull x, int p) {
		for (int i = 64; i--;) if (x >> i & 1) {
			if (!b[i]) { b[i] = x, pos[i] = p; return; }
			if (pos[i] < p) swap(b[i], x), swap(pos[i], p);
			x ^= b[i]; } }
	ull maxXor(int l, ull x = 0) { // range min: use min
		for (int i = 64; i--;) if (pos[i] >= l)
			x = max(x, x ^ b[i]);
		return x; }
};
