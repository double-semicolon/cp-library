#include "dp/lis.h"
#include "ds/bit.h"
#include "ds/cumsum2d.h"
#include "ds/lazy_segtree.h"
#include "ds/segtree.h"
#include "graph/lowlink.h"
#include "graph/maxflow.h"
#include "graph/scc.h"
#include "graph/twosat.h"
#include "math/comb.h"
#include "math/divs.h"
#include "math/mpow.h"
#include "math/prime.h"
#include "misc/compress.h"
#include "misc/rle.h"
mt19937_64 rng(7);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
void t_lis()
{
    rep(it, 2000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 6);
#include "src/dp/lis_0.inc"
        vll b(n, 1);
        rep(i, n) rep(j, i) if (a[j] < a[i]) b[i] = max(b[i], b[j] + 1);
        if (len != b || ans != *max_element(b.begin(), b.end()))
            fail("lis");
    }
}
void t_bit()
{
    rep(it, 2000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(-5, 5);
        {
#include "src/ds/bit_0.inc"
            vll b = a;
            rep(q, 10)
            {
                ll p = rnd(0, n - 1), x = rnd(-5, 5), l = rnd(0, n), r = rnd(l, n);
#include "src/ds/bit_1.inc"
                b[p] += x;
                ll w = 0;
                rep(i, l, r) w += b[i];
                if (s != w)
                    fail("bit 1");
            }
        }
        {
#include "src/ds/bit_2.inc"
            vll b = a;
            rep(q, 10)
            {
                ll l = rnd(0, n), r = rnd(l, n), x = rnd(-5, 5), p = rnd(0, n - 1);
#include "src/ds/bit_3.inc"
                rep(i, l, r) b[i] += x;
                if (v != b[p])
                    fail("bit 2");
            }
        }
    }
}
void t_cs()
{
    rep(it, 1000)
    {
        ll h = rnd(1, 5), w = rnd(1, 5);
        vvll a(h, vll(w));
        rep(i, h) rep(j, w) a[i][j] = rnd(-5, 5);
        ll i1 = rnd(0, h), i2 = rnd(i1, h), j1 = rnd(0, w), j2 = rnd(j1, w);
#include "src/ds/cumsum2d_0.inc"
        ll b = 0;
        rep(i, i1, i2) rep(j, j1, j2) b += a[i][j];
        if (s != b)
            fail("cumsum2d");
    }
}
void t_lazy()
{
    rep(it, 1000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(-5, 5);
#include "src/ds/lazy_segtree_2.inc"
#include "src/ds/lazy_segtree_0.inc"
        vll b = a;
        rep(q, 10)
        {
            ll l = rnd(0, n), r = rnd(l, n), x = rnd(-5, 5);
#include "src/ds/lazy_segtree_1.inc"
            ll w = 0;
            rep(i, l, r) b[i] += x, w += b[i];
            if (s != w)
                fail("lazy");
        }
    }
}
void t_seg()
{
    rep(it, 1000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 15);
        {
#include "src/ds/segtree_0.inc"
            vll b = a;
            rep(q, 10)
            {
                ll p = rnd(0, n - 1), x = rnd(0, 15), l = rnd(0, n - 1), r = rnd(l + 1, n);
#include "src/ds/segtree_1.inc"
                b[p] = x;
                if (m != *min_element(b.begin() + l, b.begin() + r))
                    fail("seg min");
            }
        }
        {
            const ll P = 998244353;
#include "src/ds/segtree_3.inc"
            SegTree<M_Mul> sm(a);
            rep(q, 10)
            {
                ll l = rnd(0, n), r = rnd(l, n), w = 1;
                rep(i, l, r) w = w * a[i] % P;
                if (sm.prod(l, r) != w)
                    fail("seg mul");
            }
            SegTree<M_Sum> seg(a);
            rep(q, 10)
            {
                ll l = rnd(0, n), k = rnd(1, 40);
#include "src/ds/segtree_2.inc"
                ll b = l, s = 0;
                while (b < n && s + a[b] < k) s += a[b], b++;
                if (r != b)
                    fail("seg max_right");
            }
            SegTree<M_Min> smin(a);
            SegTree<M_Max> smax(a);
            rep(q, 10)
            {
                ll l = rnd(0, n), r = rnd(0, n), x = rnd(0, 15);
                ll b1 = n, b2 = -1;
                for (ll i = n - 1; i >= l; i--)
                    if (a[i] <= x)
                        b1 = i;
                rep(i, r) if (a[i] >= x) b2 = i;
                if (smin.max_right(l, [&](ll m) { return m > x; }) != b1)
                    fail("seg first le");
                if (smax.min_left(r, [&](ll m) { return m < x; }) - 1 != b2)
                    fail("seg last ge");
            }
        }
    }
}
void t_graph()
{
    rep(it, 1000)
    {
        ll n = rnd(1, 7), m = rnd(0, 9);
        vpll es;
        string inp;
        rep(i, m)
        {
            ll a = rnd(1, n), b = rnd(1, n);
            if (a == b)
                continue;
            es.pub({a - 1, b - 1});
            inp += to_string(a) + " " + to_string(b) + "\n";
        }
        m = es.size();
        auto comps = [&](ll ban)
        {
            vll id(n, -1);
            ll c = 0;
            rep(s, n) if (id[s] == -1)
            {
                c++;
                vll st = {s};
                id[s] = s;
                while (!st.empty())
                {
                    ll v = st.back();
                    st.pob();
                    rep(i, m) if (i != ban)
                    {
                        auto [x, y] = es[i];
                        ll to = x == v ? y : y == v ? x : -1;
                        if (to != -1 && id[to] == -1)
                            id[to] = s, st.pub(to);
                    }
                }
            }
            return c;
        };
        {
            istringstream in(inp);
#define cin in
#include "src/graph/lowlink_0.inc"
#undef cin
            vpll br;
            ll base = comps(-1);
            rep(i, m) if (comps(i) > base) br.pub({min(es[i].first, es[i].second), max(es[i].first, es[i].second)});
            sort(br.begin(), br.end());
            vpll got = lk.bridges;
            sort(got.begin(), got.end());
            if (got != br)
                fail("lowlink");
        }
        {
            vvll g(n);
            for (auto [a, b] : es) g[a].pub(b);
#include "src/graph/scc_0.inc"
            vvll rc(n, vll(n, 0));
            rep(v, n) rc[v][v] = 1;
            for (auto [a, b] : es) rc[a][b] = 1;
            rep(k, n) rep(i, n) rep(j, n) if (rc[i][k] && rc[k][j]) rc[i][j] = 1;
            rep(u, n) rep(v, n) if ((s.id[u] == s.id[v]) != (rc[u][v] && rc[v][u])) fail("scc");
            for (auto [a, b] : es)
                if (s.id[a] > s.id[b])
                    fail("scc order");
        }
    }
    {
        ll n = 2, u = 0, v = 1, c = 5, s = 0, t = 1;
#include "src/graph/maxflow_0.inc"
        if (f != 5 || id != 0)
            fail("maxflow");
    }
    rep(mk, 16)
    {
        ll n = 2, i = 0, j = 1;
        bool f = mk & 1, h = mk >> 1 & 1;
#include "src/graph/twosat_0.inc"
        if (!ok || ((bool)ts.ans[i] != f && (bool)ts.ans[j] != h))
            fail("twosat");
    }
}
void t_math()
{
    {
        ll mx = 10;
#include "src/math/comb_0.inc"
        if (cb.C(5, 2) != 10 || cb.C(10, 3) != 120)
            fail("comb");
    }
    rep(a, -20, 21) rep(b, -5, 6) if (b != 0)
    {
#include "src/math/divs_0.inc"
        if (x != (ll)floor((double)a / b) || y != (ll)ceil((double)a / b))
            fail("divs");
    }
    rep(it, 500)
    {
        ll a = rnd(0, 20), e = rnd(0, 12), mod = rnd(2, 50), n = e;
#include "src/math/mpow_0.inc"
        ll p = 1 % mod, g = 0;
        rep(i, e) g = (g + p) % mod, p = p * a % mod;
        if (x != p || s != g)
            fail("mpow");
    }
    rep(n, 1, 300)
    {
        ll m = 300, x = n;
#include "src/math/prime_0.inc"
        vll bd;
        rep(d, 1, n + 1) if (n % d == 0) bd.pub(d);
        vll bp;
        rep(p, 2, n + 1)
        {
            bool pr = true;
            rep(d, 2, p) if (p % d == 0) pr = false;
            if (pr)
                bp.pub(p);
        }
        ll pd = 1;
        for (auto [p, c] : fs) rep(i, c) pd *= p;
        bool isp = n >= 2 && (ll)bd.size() == 2;
        if (f != isp || ds != bd || ps != bp || pd != n || gs != fs || (ll)mf.size() != m + 1)
            fail("prime");
    }
}
void t_misc()
{
    rep(it, 1000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(-100, 100) * 1000000007LL;
        vll o = a;
#include "src/misc/compress_0.inc"
        set<ll> st(o.begin(), o.end());
        if (m != (ll)st.size())
            fail("compress size");
        rep(i, n)
        {
            ll k = distance(st.begin(), st.find(o[i]));
            if (a[i] != k || cp.val(k) != o[i])
                fail("compress id");
        }
    }
    rep(it, 1000)
    {
        ll n = rnd(0, 9);
        string s;
        rep(i, n) s += (char)('a' + rnd(0, 2));
        string back;
        ll prev = -1;
#include "src/misc/rle_0.inc"
        for (auto [c, len] : r)
        {
            if (c == prev || len <= 0)
                fail("rle run");
            prev = c;
            back += string(len, c);
        }
        if (back != s)
            fail("rle");
    }
}
int main()
{
    t_lis();
    t_bit();
    t_cs();
    t_lazy();
    t_seg();
    t_graph();
    t_math();
    t_misc();
    cout << "ok part usage" << lf;
    return 0;
}
