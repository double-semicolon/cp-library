#include "ds/segtree.h"

SegTree<M_Min> seg(a);

seg.set(p, x);
ll m = seg.prod(l, r);

struct M_Or
{
    using S = ll;
    static S op(S a, S b) { return a | b; }
    static S e() { return 0; }
};
