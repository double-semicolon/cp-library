#include "ds/lazy_segtree.h"

vector<SL> v(n);
rep(i, n) v[i] = {a[i], 1};
LazySegTree<L_AddSum> seg(v);

seg.apply(l, r, x);
ll s = seg.prod(l, r).s;

struct L_AddSum
{
    using S = SL;
    using F = ll;
    static S op(S a, S b) { return {a.s + b.s, a.len + b.len}; }
    static S e() { return {0, 0}; }
    static S mapping(F f, S x) { return {x.s + f * x.len, x.len}; }
    static F composition(F f, F g) { return f + g; }
    static F id() { return 0; }
};
