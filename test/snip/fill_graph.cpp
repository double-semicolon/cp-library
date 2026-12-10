#include "base.h"
#include "graph/dijkstra.h"
mt19937_64 rng(23);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
bool jump()
{
    rep(it, 6000)
    {
        ll n = rnd(1, 9), K = rnd(1, 5), s = rnd(0, n - 1), ty = rnd(0, 2);
        vvll g(n);
        rep(i, 1, n)
        {
            ll p = ty == 0 ? rnd(0, i - 1) : ty == 1 ? i - 1 : rnd(0, min(i - 1, 1LL));
            g[i].pub(p), g[p].pub(i);
        }
#include "pattern/state_graph_2.inc"
        vvll ds(n, vll(n, INF));
        rep(a, n)
        {
            ds[a][a] = 0;
            queue<ll> r;
            r.push(a);
            while (!r.empty())
            {
                ll v = r.front();
                r.pop();
                for (ll u : g[v])
                    if (ds[a][u] == INF)
                        ds[a][u] = ds[a][v] + 1, r.push(u);
            }
        }
        vll b(n, -1);
        queue<ll> r;
        b[s] = 0, r.push(s);
        while (!r.empty())
        {
            ll v = r.front();
            r.pop();
            rep(u, n) if (ds[v][u] == K && b[u] == -1) b[u] = b[v] + 1, r.push(u);
        }
        if (b != d)
            return false;
    }
    return true;
}
bool re4()
{
    rep(it, 6000)
    {
        ll n = rnd(2, 9), m = rnd(0, 6), s = rnd(0, n - 1);
        vll x(n);
        x[0] = rnd(0, 5);
        rep(i, 1, n) x[i] = x[i - 1] + rnd(1, 6);
        vvll ds(n, vll(n, INF));
        rep(i, n) ds[i][i] = 0;
#include "pattern/range_edge_2.inc"
        rep(i, m)
        {
            ll a1 = rnd(0, n - 2), a2 = rnd(a1 + 1, n - 1), b1 = rnd(a2, n - 1), b2 = rnd(b1 + 1, n), w = rnd(0, 9);
            ll l = a1, r = a2, L = b1, R = b2;
            if (rnd(0, 1))
                swap(l, L), swap(r, R);
            add(l, r, L, R, w);
            rep(u, l, r) rep(v, L, R) chmin(ds[u][v], w + abs(x[u] - x[v]));
        }
        rep(k, n) rep(i, n) rep(j, n) chmin(ds[i][j], ds[i][k] + ds[k][j]);
        for (auto &es : g)
            for (auto [v, w] : es)
                if (w < 0)
                    return false;
        vll d = dijkstra(g, S + s);
        rep(v, n) if (d[S + v] != ds[s][v]) return false;
    }
    return true;
}
int main()
{
    if (!re4())
    {
        cout << "NG range_edge_2" << endl;
        return 1;
    }
    if (!jump())
    {
        cout << "NG state_graph_2" << endl;
        return 1;
    }
    cout << "ok snippets fill graph" << lf;
    return 0;
}
