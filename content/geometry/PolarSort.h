/**
 * Author: Ulf Lundstrom
 * Date: 2009-02-26
 * License: CC0
 * Source: My head with inspiration from tinyKACTL
 * Description: Polar sort around o on top of KACTL Point<ll>: counter-clockwise angle in [0, 2pi)
 *  from the +x axis (or from direction d), same direction ordered by distance, copies of o first.
 *  Strict weak ordering in every case; no special case for o is needed because half(0,0) = 0
 *  and dist2 = 0 makes o the smallest key.
 *  Exact while |coordinate - o| <= 2e9 (each product <= 4e18; nothing is subtracted).
 * Status: tested against an angle brute force and an __int128 reference
 */
#pragma once
#include "Point.h"
typedef Point<ll> P;

int half(P p) { return p.y < 0 || (p.y == 0 && p.x < 0); }
void polarSort(vector<P>& v, P o) {
	sort(all(v), [&](P a, P b) {
		a = a - o, b = b - o;
		return make_tuple(half(a), a.y * b.x, a.dist2()) < make_tuple(half(b), a.x * b.y, b.dist2());
	});
}
// Same, starting from direction d instead of +x (rotating sweeps). Needs |d| <= 2e9 too.
void polarSortFrom(vector<P>& v, P o, P d) {
	auto h = [&](P p) { ll c = d.cross(p); return c < 0 || (c == 0 && d.dot(p) < 0); };
	sort(all(v), [&](P a, P b) {
		a = a - o, b = b - o;
		return make_tuple(h(a), a.y * b.x, a.dist2()) < make_tuple(h(b), a.x * b.y, b.dist2());
	});
}
