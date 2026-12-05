#include "ds/segtree.h"

mt19937_64 rng(1);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

template <class M, class Gen, class Eq>
void run(const string &name, Gen gen, Eq eq)
{
    using S = typename M::S;
    rep(it, 300)
    {
        ll n = rnd(0, 20);
        vector<S> a(n);
        rep(i, n) a[i] = gen();
        SegTree<M> seg(a);
        rep(q, 100)
        {
            ll t = n ? rnd(0, 3) : 2;
            if (t == 0)
            {
                ll p = rnd(0, n - 1);
                S x = gen();
                a[p] = x;
                seg.set(p, x);
            }
            if (t == 1)
            {
                ll p = rnd(0, n - 1);
                S x = gen();
                a[p] = M::op(a[p], x);
                seg.chop(p, x);
            }
            if (t == 2)
            {
                ll l = rnd(0, n), r = rnd(l, n);
                S s = M::e();
                rep(i, l, r) s = M::op(s, a[i]);
                if (!eq(s, seg.prod(l, r)))
                    fail(name + " prod");
            }
            if (t == 3)
            {
                ll p = rnd(0, n - 1);
                if (!eq(a[p], seg.get(p)))
                    fail(name + " get");
                S s = M::e();
                rep(i, n) s = M::op(s, a[i]);
                if (!eq(s, seg.all_prod()))
                    fail(name + " all_prod");
            }
        }
        vector<S> v = seg.to_vec();
        rep(i, n) if (!eq(a[i], v[i])) fail(name + " to_vec");
    }
    cout << "ok " << name << lf;
}

template <class M, class Gen, class Pred>
void search(const string &name, Gen gen, Pred pred)
{
    using S = typename M::S;
    rep(it, 300)
    {
        ll n = rnd(0, 20);
        vector<S> a(n);
        rep(i, n) a[i] = gen();
        SegTree<M> seg(a);
        rep(q, 50)
        {
            ll k = rnd(-2, 40);
            auto f = [&](S v)
            { return pred(v, k); };
            ll l = rnd(0, n);
            ll r = l;
            S s = M::e();
            while (r < n && f(M::op(s, a[r])))
                s = M::op(s, a[r++]);
            if (seg.max_right(l, f) != r)
                fail(name + " max_right");
            ll r2 = rnd(0, n);
            ll l2 = r2;
            s = M::e();
            while (l2 > 0 && f(M::op(a[l2 - 1], s)))
                s = M::op(a[--l2], s);
            if (seg.min_left(r2, f) != l2)
                fail(name + " min_left");
        }
    }
    cout << "ok " << name << " search" << lf;
}

int main()
{
    auto eq = [](auto a, auto b)
    { return a == b; };
    auto small = []
    { return rnd(-50, 50); };
    auto pos = []
    { return rnd(0, 10); };
    auto pr = []
    { return pll{rnd(-5, 5), rnd(0, 20)}; };
    const ll P = 998244353;

    run<M_Sum>("M_Sum", small, eq);
    run<M_Min>("M_Min", small, eq);
    run<M_Max>("M_Max", small, eq);
    run<M_Xor>("M_Xor", pos, eq);
    run<M_Or>("M_Or", pos, eq);
    run<M_And>("M_And", pos, eq);
    run<M_Gcd>("M_Gcd", pos, eq);
    run<M_MinIdx>("M_MinIdx", pr, eq);
    run<M_MaxIdx>("M_MaxIdx", pr, eq);
    run<M_Affine<P>>("M_Affine", [&]
                     { return pll{rnd(0, P - 1), rnd(0, P - 1)}; }, eq);
    run<M_MaxSubarray>(
        "M_MaxSubarray", []
        { ll x = rnd(-9, 9); return M_MaxSubarray::S{x, x, x, x}; },
        [](M_MaxSubarray::S a, M_MaxSubarray::S b)
        { return a.tot == b.tot && a.pre == b.pre && a.suf == b.suf && a.best == b.best; });

    search<M_Sum>("M_Sum", pos, [](ll v, ll k)
                  { return v <= max(k, 0LL); });
    search<M_Min>("M_Min", small, [](ll v, ll k)
                  { return v >= k - 20; });
    search<M_Max>("M_Max", small, [](ll v, ll k)
                  { return v <= k - 20; });

    rep(it, 300)
    {
        ll n = rnd(1, 12);
        vll a(n);
        rep(i, n) a[i] = rnd(-9, 9);
        vector<M_MaxSubarray::S> v(n);
        rep(i, n) v[i] = {a[i], a[i], a[i], a[i]};
        SegTree<M_MaxSubarray> seg(v);
        rep(l, n) rep(r, l + 1, n + 1)
        {
            ll best = -INF;
            rep(i, l, r)
            {
                ll s = 0;
                rep(j, i, r) s += a[j], chmax(best, s);
            }
            if (seg.prod(l, r).best != best)
                fail("M_MaxSubarray meaning");
        }
        vpll w(n);
        rep(i, n) w[i] = {a[i], i};
        SegTree<M_MinIdx> mn(w);
        rep(i, n) w[i] = {a[i], -i};
        SegTree<M_MaxIdx> mx(w);
        rep(l, n) rep(r, l + 1, n + 1)
        {
            ll lo = l, hi = l;
            rep(i, l, r)
            {
                if (a[i] < a[lo])
                    lo = i;
                if (a[i] > a[hi])
                    hi = i;
            }
            if (mn.prod(l, r).second != lo || -mx.prod(l, r).second != hi)
                fail("M_MinIdx / M_MaxIdx meaning");
        }
        vpll fs(n);
        rep(i, n) fs[i] = {rnd(0, P - 1), rnd(0, P - 1)};
        SegTree<M_Affine<P>> af(fs);
        ll x = rnd(0, P - 1), y = x;
        rep(i, n) y = (fs[i].first * y + fs[i].second) % P;
        if (M_Affine<P>::eval(af.all_prod(), x) != y)
            fail("M_Affine meaning");
    }
    cout << "ok meaning" << lf;
    return 0;
}
