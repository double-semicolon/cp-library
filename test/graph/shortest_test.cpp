#include "graph/bfs.h"
#include "graph/bfs01.h"
#include "graph/dijkstra.h"
#include "graph/bellman_ford.h"
#include "graph/warshall_floyd.h"

mt19937_64 rng(12);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

vvpll gen(ll n, ll lo, ll hi, bool und, bool dag)
{
    vvpll g(n);
    ll m = rnd(0, 2 * n);
    rep(i, m)
    {
        ll a = rnd(0, n - 1), b = rnd(0, n - 1), w = rnd(lo, hi);
        if (dag)
        {
            if (a == b)
                continue;
            if (a > b)
                swap(a, b);
        }
        g[a].push_back({b, w});
        if (und)
            g[b].push_back({a, w});
    }
    return g;
}

vll brute(const vvpll &g, const vll &starts)
{
    ll n = g.size();
    vll d(n, INF);
    for (ll s : starts)
        d[s] = 0;
    rep(i, n) rep(u, n)
    {
        if (d[u] == INF)
            continue;
        for (auto [v, w] : g[u])
            d[v] = min(d[v], d[u] + w);
    }
    return d;
}

void test_bfs()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vvpll gw = gen(n, 1, 1, it % 2, false);
        vvll g(n);
        rep(u, n) for (auto [v, w] : gw[u]) g[u].push_back(v);
        vll st;
        ll k = rnd(1, 3);
        rep(i, k) st.push_back(rnd(0, n - 1));
        vll d = bfs(g, st), e = brute(gw, st);
        rep(i, n) if (d[i] != (e[i] == INF ? -1 : e[i])) fail("bfs");
        ll s = st[0];
        if (bfs(g, {s}) != bfs(g, vll{s}))
            fail("bfs single");
    }
}

void test_bfs01()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vvpll g = gen(n, 0, 1, it % 2, false);
        ll s = rnd(0, n - 1);
        if (bfs01(g, s) != brute(g, {s}))
            fail("bfs01");
    }
}

void test_dijkstra()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vvpll g = gen(n, 0, it % 3 ? 20 : 1000000000000LL, it % 2, false);
        ll s = rnd(0, n - 1);
        vll e = brute(g, {s});
        if (dijkstra(g, s) != e)
            fail("dijkstra");
        auto [d, prev] = dijkstra_prev(g, s);
        if (d != e)
            fail("dijkstra_prev dist");
        rep(t, n)
        {
            vll p = restore_path(prev, s, t);
            if (e[t] == INF)
            {
                if (!p.empty())
                    fail("path unreachable");
                continue;
            }
            if (p.empty() || p[0] != s || p.back() != t)
                fail("path ends");
            ll len = 0;
            rep(i, (ll)p.size() - 1)
            {
                ll best = INF;
                for (auto [v, w] : g[p[i]])
                    if (v == p[i + 1])
                        best = min(best, w);
                if (best == INF)
                    fail("path edge");
                len += best;
            }
            if (len != e[t])
                fail("path length");
        }
    }
}

void test_bellman_ford()
{
    ll neg = 0;
    rep(it, 6000)
    {
        ll n = rnd(1, 7);
        vvpll g = gen(n, it % 2 ? -3 : -8, 10, false, false);
        ll s = rnd(0, n - 1);
        vvll reach(n, vll(n, 0));
        rep(i, n) reach[i][i] = 1;
        rep(u, n) for (auto [v, w] : g[u]) reach[u][v] = 1;
        rep(k, n) rep(i, n) rep(j, n) if (reach[i][k] && reach[k][j]) reach[i][j] = 1;
        vll bad(n, 0);
        rep(c, n)
        {
            vll f(n, INF);
            f[c] = 0;
            ll best = INF;
            rep(step, n)
            {
                vll h(n, INF);
                rep(u, n)
                {
                    if (f[u] == INF)
                        continue;
                    for (auto [v, w] : g[u])
                        h[v] = min(h[v], f[u] + w);
                }
                f = h;
                best = min(best, f[c]);
            }
            if (best < 0)
                bad[c] = 1;
        }
        vll f(n, INF), e(n, INF);
        f[s] = 0;
        e[s] = 0;
        rep(step, n - 1)
        {
            vll h(n, INF);
            rep(u, n)
            {
                if (f[u] == INF)
                    continue;
                for (auto [v, w] : g[u])
                    h[v] = min(h[v], f[u] + w);
            }
            f = h;
            rep(i, n) e[i] = min(e[i], f[i]);
        }
        rep(v, n)
        {
            bool inf = false;
            rep(c, n) if (reach[s][c] && bad[c] && reach[c][v]) inf = true;
            if (!reach[s][v])
                e[v] = INF;
            else if (inf)
                e[v] = -INF, neg++;
        }
        if (bellman_ford(g, s) != e)
            fail("bellman_ford");
    }
    if (neg < 1000)
        fail("bellman_ford: too few negative cases");
    rep(it, 2000)
    {
        ll n = rnd(1, 9);
        vvpll g = gen(n, -10, 10, false, true);
        ll s = rnd(0, n - 1);
        if (bellman_ford(g, s) != brute(g, {s}))
            fail("bellman_ford dag");
    }
}

void test_warshall_floyd()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 8);
        bool dag = it % 3 == 0;
        vvpll g = gen(n, dag ? -10 : 0, 10, it % 2 && !dag, dag);
        vvll d(n, vll(n, INF));
        rep(i, n) d[i][i] = 0;
        rep(u, n) for (auto [v, w] : g[u]) chmin(d[u][v], w);
        d = warshall_floyd(d);
        rep(s, n) if (d[s] != brute(g, {s})) fail("warshall_floyd");
        rep(q, 5)
        {
            ll u = rnd(0, n - 1), v = rnd(0, n - 1), w = rnd(0, 10);
            if (dag)
            {
                if (u == v)
                    continue;
                if (u > v)
                    swap(u, v);
                w = rnd(-10, 10);
            }
            g[u].push_back({v, w});
            wf_add_edge(d, u, v, w);
            rep(s, n) if (d[s] != brute(g, {s})) fail("wf_add_edge");
        }
    }
}

int main()
{
    test_bfs();
    test_bfs01();
    test_dijkstra();
    test_bellman_ford();
    test_warshall_floyd();
    cout << "ok bfs bfs01 dijkstra bellman_ford warshall_floyd" << lf;
    return 0;
}
