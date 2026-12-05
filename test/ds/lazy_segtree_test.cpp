#include "ds/lazy_segtree.h"

mt19937_64 rng(2);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

bool same(ll a, ll b) { return a == b; }
bool same(pll a, pll b) { return a == b; }
bool same(SL a, SL b) { return a.s == b.s && a.len == b.len; }

template <class M, class Leaf, class Ap, class Agg, class GenF>
void run(const string &name, ll lo, ll hi, Leaf leaf, Ap ap, Agg agg, GenF genf)
{
    using S = typename M::S;
    using F = typename M::F;
    rep(it, 300)
    {
        ll n = rnd(0, 20);
        vll a(n);
        rep(i, n) a[i] = rnd(lo, hi);
        vector<S> v(n);
        rep(i, n) v[i] = leaf(a[i]);
        LazySegTree<M> seg(v);
        rep(q, 100)
        {
            ll t = n ? rnd(0, 4) : 2;
            if (t == 0)
            {
                ll l = rnd(0, n), r = rnd(l, n);
                F f = genf();
                rep(i, l, r) ap(a[i], f);
                seg.apply(l, r, f);
            }
            if (t == 1)
            {
                ll p = rnd(0, n - 1);
                F f = genf();
                ap(a[p], f);
                seg.apply(p, f);
            }
            if (t == 2)
            {
                ll l = rnd(0, n), r = rnd(l, n);
                if (!same(agg(a, l, r), seg.prod(l, r)))
                    fail(name + " prod");
            }
            if (t == 3)
            {
                ll p = rnd(0, n - 1);
                a[p] = rnd(lo, hi);
                seg.set(p, leaf(a[p]));
            }
            if (t == 4)
            {
                ll p = rnd(0, n - 1);
                if (!same(agg(a, p, p + 1), seg.get(p)))
                    fail(name + " get");
                if (!same(agg(a, 0, n), seg.all_prod()))
                    fail(name + " all_prod");
            }
        }
        vector<S> w = seg.to_vec();
        rep(i, n) if (!same(agg(a, i, i + 1), w[i])) fail(name + " to_vec");
    }
    cout << "ok " << name << lf;
}

int main()
{
    const ll P = 998244353;
    auto id = [](ll x)
    { return x; };
    auto one = [](ll x)
    { return SL{x, 1}; };
    auto add = [](ll &x, ll f)
    { x += f; };
    auto upd = [](ll &x, ll f)
    { x = f; };
    auto mn = [](const vll &a, ll l, ll r)
    { ll s = INF; rep(i, l, r) chmin(s, a[i]); return s; };
    auto mx = [](const vll &a, ll l, ll r)
    { ll s = -INF; rep(i, l, r) chmax(s, a[i]); return s; };
    auto sm = [](const vll &a, ll l, ll r)
    { ll s = 0; rep(i, l, r) s += a[i]; return SL{s, r - l}; };
    auto gen = []
    { return rnd(-20, 20); };

    run<L_AddMin>("L_AddMin", -50, 50, id, add, mn, gen);
    run<L_AddMax>("L_AddMax", -50, 50, id, add, mx, gen);
    run<L_AddSum>("L_AddSum", -50, 50, one, add, sm, gen);
    run<L_UpdMin>("L_UpdMin", -50, 50, id, upd, mn, gen);
    run<L_UpdMax>("L_UpdMax", -50, 50, id, upd, mx, gen);
    run<L_UpdSum>("L_UpdSum", -50, 50, one, upd, sm, gen);
    run<L_ChminMin>(
        "L_ChminMin", -50, 50, id, [](ll &x, ll f)
        { chmin(x, f); },
        mn, [&]
        { return rnd(-60, 60); });
    run<L_ChmaxMax>(
        "L_ChmaxMax", -50, 50, id, [](ll &x, ll f)
        { chmax(x, f); },
        mx, [&]
        { return rnd(-60, 60); });
    run<L_AffineSum<P>>(
        "L_AffineSum", 0, P - 1, one, [&](ll &x, pll f)
        { x = (f.first * x + f.second) % P; },
        [&](const vll &a, ll l, ll r)
        { ll s = 0; rep(i, l, r) s = (s + a[i]) % P; return SL{s, r - l}; },
        [&]
        { return pll{rnd(0, P - 1), rnd(0, P - 1)}; });
    run<L_FlipSum>(
        "L_FlipSum", 0, 1, one, [](ll &x, bool f)
        { if (f) x ^= 1; },
        sm, [&]
        { return (bool)rnd(0, 1); });
    run<L_AddMinCnt>(
        "L_AddMinCnt", -5, 5, [](ll x)
        { return pll{x, 1}; },
        add, [](const vll &a, ll l, ll r)
        {
            pll s = {INF, 0};
            rep(i, l, r)
            {
                if (a[i] < s.first)
                    s = {a[i], 0};
                if (a[i] == s.first)
                    s.second++;
            }
            return s; },
        [&]
        { return rnd(-3, 3); });

    rep(it, 300)
    {
        ll n = rnd(0, 20);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 10);
        vector<SL> v(n);
        rep(i, n) v[i] = {a[i], 1};
        LazySegTree<L_AddSum> seg(v);
        LazySegTree<L_AddMin> smin(a);
        rep(q, 50)
        {
            ll l = rnd(0, n), r = rnd(l, n), x = rnd(0, 5);
            rep(i, l, r) a[i] += x;
            seg.apply(l, r, x);
            smin.apply(l, r, x);
            ll k = rnd(0, 80);
            ll p = rnd(0, n), e = p, s = 0;
            while (e < n && s + a[e] <= k)
                s += a[e++];
            if (seg.max_right(p, [&](SL t)
                              { return t.s <= k; }) != e)
                fail("max_right sum");
            ll p2 = rnd(0, n), b = p2;
            s = 0;
            while (b > 0 && s + a[b - 1] <= k)
                s += a[--b];
            if (seg.min_left(p2, [&](SL t)
                             { return t.s <= k; }) != b)
                fail("min_left sum");
            ll th = rnd(0, 30);
            e = p;
            while (e < n && a[e] >= th)
                e++;
            if (smin.max_right(p, [&](ll t)
                               { return t >= th; }) != e)
                fail("max_right min");
            b = p2;
            while (b > 0 && a[b - 1] >= th)
                b--;
            if (smin.min_left(p2, [&](ll t)
                              { return t >= th; }) != b)
                fail("min_left min");
        }
    }
    cout << "ok search" << lf;
    return 0;
}
