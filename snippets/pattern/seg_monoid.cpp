struct M_Par
{
    using S = pll;
    static S op(S a, S b) { return {a.fi + b.fi, min(a.se, a.fi + b.se)}; }
    static S e() { return {0, 0}; }
};
SegTree<M_Par> seg(v);
