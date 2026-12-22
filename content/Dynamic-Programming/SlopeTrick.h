/**
 * Author:
 * Date:
 * License:
 * Source:
 * Description: Slope trick, convex piecewise-linear $f$ on integers.
 * L holds the breakpoints left of the minimum (max-heap), R those right
 * of it (min-heap); each changes the slope by 1. minf $= \min f$, and
 * every x in [topL, topR] is optimal. slide(a, b) sets $f(x)$ to the
 * min of $f(y)$ over $x-b \le y \le x-a$; a shift by k is slide(k, k).
 * For a hard bound add K copies of a hinge, K above any later slope.
 * absorb(g) does f += g and empties g (merge small into large).
 * Time: O(\log n) per operation, eval O(size)
 * Status: stress-tested against brute force
 */
#pragma once

struct SlopeTrick {
	static constexpr ll INF = LLONG_MAX / 4;
	priority_queue<ll> L;
	priority_queue<ll, vector<ll>, greater<ll>> R;
	ll minf = 0, addL = 0, addR = 0;
	ll topL() { return sz(L) ? L.top() + addL : -INF; }
	ll topR() { return sz(R) ? R.top() + addR : INF; }
	void pushL(ll a) { L.push(a - addL); }
	void pushR(ll a) { R.push(a - addR); }
	void addXMinusA(ll a) { // f += max(0, x - a) __/
		minf += max(0LL, topL() - a);
		pushL(a); pushR(topL()); L.pop();
	}
	void addAMinusX(ll a) { // f += max(0, a - x) \__
		minf += max(0LL, a - topR());
		pushR(a); pushL(topR()); R.pop();
	}
	void addAbs(ll a) { addXMinusA(a); addAMinusX(a); }
	void prefixMin() { R = {}; } // min over y <= x
	void suffixMin() { L = {}; } // min over y >= x
	void slide(ll a, ll b) { addL += a, addR += b; }
	void absorb(SlopeTrick& g) {
		minf += g.minf;
		for (; sz(g.L); g.L.pop())
			addAMinusX(g.L.top() + g.addL);
		for (; sz(g.R); g.R.pop())
			addXMinusA(g.R.top() + g.addR);
	}
	ll eval(ll x) { // f(x)
		ll r = minf;
		for (auto l = L; sz(l); l.pop())
			r += max(0LL, l.top() + addL - x);
		for (auto q = R; sz(q); q.pop())
			r += max(0LL, x - q.top() - addR);
		return r;
	}
};
