#include "graph/diameter.h"
#include "graph/reroot.h"
#include "graph/scc.h"
#include "graph/topo.h"
#include "graph/tree.h"
#include "graph/uf.h"
mt19937_64 rng(31);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 20000)
    {
        ll N = rnd(1, 9), one = it % 2, n = N + one;
        vvll g(n);
        vvpll gw(n);
        vvll ds(n, vll(n, INF)), dw(n, vll(n, INF));
        rep(v, one, n) ds[v][v] = dw[v][v] = 0;
        rep(i, 1, N)
        {
            ll a = i + one, b = rnd(0, i - 1) + one, w = rnd(0, 9);
            g[a].pub(b), g[b].pub(a);
            gw[a].pub({b, w}), gw[b].pub({a, w});
            ds[a][b] = ds[b][a] = 1;
            dw[a][b] = dw[b][a] = w;
        }
        rep(k, n) rep(i, n) rep(j, n)
        {
            ds[i][j] = min(ds[i][j], ds[i][k] + ds[k][j]);
            dw[i][j] = min(dw[i][j], dw[i][k] + dw[k][j]);
        }
        vll far = reroot<ll>(
            g, 0,
            [&](ll a, ll b) { return max(a, b); },
            [&](ll x, ll v, ll p) { return x + 1; },
            [&](ll x, ll v) { return x; });
        vll farw = reroot<ll>(
            gw, 0,
            [&](ll a, ll b) { return max(a, b); },
            [&](ll x, ll v, ll p, ll w) { return x + w; },
            [&](ll x, ll v) { return x; });
        if ((ll)far.size() != n)
            fail("reroot size");
        ll b1 = 0, b2 = 0;
        rep(v, one, n)
        {
            ll m1 = 0, m2 = 0;
            rep(u, one, n) m1 = max(m1, ds[v][u]), m2 = max(m2, dw[v][u]);
            if (far[v] != m1 || farw[v] != m2)
                fail("reroot far");
            b1 = max(b1, m1), b2 = max(b2, m2);
        }
        auto [len, path] = diameter(g);
        auto [lenw, pathw] = diameter(gw);
        if (len != b1 || lenw != b2)
            fail("diameter len");
        if (ds[path[0]][path.back()] != len || (ll)path.size() != len + 1)
            fail("diameter path");
        if (dw[pathw[0]][pathw.back()] != lenw)
            fail("diameter path w");
        rep(i, (ll)pathw.size() - 1) if (ds[pathw[i]][pathw[i + 1]] != 1) fail("diameter adj");
        rep(v, one, n)
        {
            ll m = 0;
            rep(u, one, n) m = max(m, dw[v][u]);
            if (max(dw[v][pathw[0]], dw[v][pathw.back()]) != m)
                fail("diameter far end");
        }
    }
    {
        vvll g(4);
        g[3].pub(1), g[1].pub(2);
        vll ord = topo_sort(g);
        if (ord != vll{0, 3, 1, 2})
            fail("topo one");
        vvll h(3);
        h[1].pub(1);
        if ((ll)topo_sort(h).size() != 2)
            fail("topo loop");
        UF uf(4);
        uf.unite(1, 2), uf.unite(2, 3);
        if (uf.cnt != 2)
            fail("uf cnt one");
        vvll c(4);
        c[1].pub(2), c[2].pub(3), c[3].pub(1);
        SCC s(c);
        if (s.cnt != 2)
            fail("scc cnt one");
    }
    cout << "ok one indexed" << lf;
    return 0;
}
