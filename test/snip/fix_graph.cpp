#include "base.h"
#include <atcoder/mincostflow>
#include "graph/bellman_ford.h"
#include "graph/dijkstra.h"
#include "graph/uf.h"
mt19937_64 rng(11);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
vector<vector<pll>> h;
vll w, bt;
ll L, cm;
void go(ll u, ll dep, ll cur, ll cost)
{
    cur += w[u];
    chmin(bt[u], cost);
    if (dep == L)
        return;
    for (auto [v, c] : h[u]) go(v, dep + 1, cur, cost + cur + cm * c);
}
bool dc()
{
    rep(it, 2500)
    {
        ll n = rnd(1, 3), m = rnd(0, 6), s = rnd(0, n - 1), t = rnd(0, n - 1);
#include "pattern/diff_constraint_0.inc"
        vector<array<ll, 3>> cs;
        rep(i, m)
        {
            ll u = rnd(0, n - 1), v = rnd(0, n - 1), c = rnd(-2, 2), ty = rnd(0, 2);
            if (ty == 0)
                le(u, v, c), cs.push_back({u, v, c});
            else if (ty == 1)
                le(v, u, -c), cs.push_back({v, u, -c});
            else
                le(u, v, c), le(v, u, -c), cs.push_back({u, v, c}), cs.push_back({v, u, -c});
        }
#include "pattern/diff_constraint_1.inc"
        bool fe = false;
        ll mx = -INF, mn = INF, B = 17;
        vll y(n);
        ll tot = 1;
        rep(i, n) tot *= B;
        rep(b, tot)
        {
            ll r = b;
            rep(i, n) y[i] = r % B, r /= B;
            bool good = true;
            for (auto [u, v, c] : cs)
                if (y[v] - y[u] > c)
                    good = false;
            if (!good)
                continue;
            fe = true;
            chmax(mx, y[t] - y[s]);
            chmin(mn, y[t] - y[s]);
        }
        if (fe != ok)
            return false;
        if (!ok)
            continue;
        for (auto [u, v, c] : cs)
            if (x[v] - x[u] > c)
                return false;
        rep(v, n) if (x[v] > 0) return false;
        if (hi == INF ? mx < 8 : mx != hi)
            return false;
        if (lo == -INF ? mn > -8 : mn != lo)
            return false;
    }
    rep(it, 1500)
    {
        ll N = rnd(1, 4), m = rnd(0, 4);
        ll n = N + 1, s = 0, t = N;
#include "pattern/diff_constraint_0.inc"
        vector<array<ll, 3>> cs;
        rep(i, m)
        {
            ll L = rnd(1, N), R = rnd(L, N), S = rnd(1, 6);
            cs.push_back({L, R, S});
            le(L - 1, R, S);
            le(R, L - 1, -S);
        }
        rep(j, 1, N + 1) le(j, j - 1, -1);
#include "pattern/diff_constraint_1.inc"
        ll bs = INF, tot = 1;
        rep(i, N) tot *= 6;
        vll a(N);
        rep(b, tot)
        {
            ll r = b, sm = 0;
            rep(i, N) a[i] = r % 6 + 1, r /= 6, sm += a[i];
            bool good = true;
            for (auto [L, R, S] : cs)
            {
                ll z = 0;
                rep(i, L - 1, R) z += a[i];
                if (z != S)
                    good = false;
            }
            if (good)
                chmin(bs, sm);
        }
        if ((bs == INF) != !ok)
            return false;
        if (ok && lo != bs)
            return false;
        if (hi < lo)
            return false;
    }
    return true;
}
bool wk(ll h, ll w, const vector<vector<char>> &ob, vector<pll> st, ll ty)
{
    vector<vector<char>> vis(h, vector<char>(w, 0));
    queue<pll> q;
    for (auto [y, x] : st)
        if (!ob[y][x] && !vis[y][x])
            vis[y][x] = 1, q.push({y, x});
    ll dy[4] = {0, 0, 1, -1}, dx[4] = {1, -1, 0, 0};
    while (!q.empty())
    {
        auto [y, x] = q.front();
        q.pop();
        rep(k, 4)
        {
            ll ny = y + dy[k], nx = x + dx[k];
            if (ny < 0 || ny >= h || nx < 0 || nx >= w || ob[ny][nx] || vis[ny][nx])
                continue;
            vis[ny][nx] = 1;
            q.push({ny, nx});
        }
    }
    if (ty == 0)
        return vis[h - 1][w - 1];
    if (ty == 1)
        return vis[0][w - 1];
    rep(x, w) if (vis[h - 1][x]) return true;
    return false;
}
bool big()
{
    rep(it, 6000)
    {
        ll h = rnd(1, 5), w = rnd(1, 5);
        vector<vector<char>> ob(h, vector<char>(w, 0));
        vll r, c;
        ll pr = rnd(1, 6);
        rep(y, h) rep(x, w)
        {
            if (rnd(0, 9) >= pr)
                continue;
            ob[y][x] = 1;
            r.pub(y), c.pub(x);
        }
        ll K = r.size();
        bool cl = !ob[0][0] && !ob[h - 1][w - 1], cr = !ob[h - 1][0] && !ob[0][w - 1];
        if (cl)
        {
#include "pattern/grid_bfs_2.inc"
            if (can != wk(h, w, ob, {{0, 0}}, 0))
                return false;
        }
        map<pll, ll> id;
        rep(i, K) id[{r[i], c[i]}] = i;
        UF u1(K + 2), u2(K + 2);
        rep(i, K)
        {
            rep(dx, -1, 2) rep(dy, -1, 2)
            {
                auto it2 = id.find({r[i] + dx, c[i] + dy});
                if (it2 != id.end())
                    u1.unite(i, it2->se), u2.unite(i, it2->se);
            }
            if (c[i] == 0 || r[i] == 0)
                u1.unite(i, K);
            if (r[i] == h - 1 || c[i] == w - 1)
                u1.unite(i, K + 1);
            if (c[i] == 0)
                u2.unite(i, K);
            if (c[i] == w - 1)
                u2.unite(i, K + 1);
        }
        if (cr && !u1.same(K, K + 1) != wk(h, w, ob, {{h - 1, 0}}, 1))
            return false;
        vector<pll> st;
        rep(x, w) st.pub({0, x});
        if (!u2.same(K, K + 1) != wk(h, w, ob, st, 2))
            return false;
    }
    return true;
}
bool tr()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 4), m = rnd(0, 4);
        vll d(n), u(m), v(m), c(m);
        rep(i, n) d[i] = rnd(-1, 2);
        rep(i, m) u[i] = rnd(0, n - 1), v[i] = rnd(0, n - 1), c[i] = rnd(0, 3);
#include "guide/acl_5.inc"
        ll bs = INF, tot = 1;
        rep(i, m) tot *= 5;
        rep(b, tot)
        {
            vll e = d;
            ll r = b, cs = 0;
            rep(i, m)
            {
                ll k = r % 5;
                r /= 5;
                e[u[i]] -= k, e[v[i]] += k, cs += k * c[i];
            }
            bool good = true;
            rep(i, n) if (e[i] < 0) good = false;
            if (good)
                chmin(bs, cs);
        }
        if (ans != (bs == INF ? -1 : bs))
            return false;
    }
    rep(it, 3000)
    {
        ll N = rnd(1, 4), m = rnd(0, 3);
        vll A(N), lq(m), rq(m);
        rep(i, N) A[i] = rnd(0, 2);
        rep(i, m) lq[i] = rnd(1, N), rq[i] = rnd(lq[i], N);
        ll n = N + 1;
        vll d(n, 0), u(m), v(m), c(m, 1);
        rep(j, 1, N) d[j] = A[j] - A[j - 1];
        d[N] = 1000000000000000000LL;
        rep(i, m) u[i] = rq[i], v[i] = lq[i] - 1;
#include "guide/acl_5.inc"
        ll bs = INF, tot = 1;
        rep(i, m) tot *= 5;
        rep(b, tot)
        {
            vll e = A;
            ll r = b, cs = 0;
            rep(i, m)
            {
                ll k = r % 5;
                r /= 5;
                cs += k;
                rep(j, lq[i] - 1, rq[i]) e[j] += k;
            }
            bool good = true;
            rep(j, 1, N) if (e[j] < e[j - 1]) good = false;
            if (good)
                chmin(bs, cs);
        }
        if (ans != (bs == INF ? -1 : bs))
            return false;
    }
    return true;
}
bool fc()
{
    rep(it, 4000)
    {
        ll n = rnd(1, 7), m = rnd(0, 9), q = rnd(0, 8);
        vector<tuple<ll, ll, ll>> es;
        rep(i, m) es.push_back({rnd(1, 6), rnd(0, n - 1), rnd(0, n - 1)});
        sort(es.begin(), es.end());
        if (it % 2)
            reverse(es.begin(), es.end());
        vll a(q), b(q);
        rep(j, q) a[j] = rnd(0, n - 1), b[j] = rnd(0, n - 1);
#include "pattern/mst_1.inc"
        rep(j, q)
        {
            ll bs = -1;
            if (a[j] != b[j])
            {
                UF u2(n);
                for (auto [w, x, y] : es)
                {
                    u2.unite(x, y);
                    if (u2.same(a[j], b[j]))
                    {
                        bs = w;
                        break;
                    }
                }
            }
            if (bs != ans[j])
                return false;
        }
    }
    return true;
}
bool re()
{
    rep(it, 4000)
    {
        ll n = rnd(1, 7), m = rnd(0, 6), s = rnd(0, n - 1), t = rnd(0, n - 1);
        vvll ds(n, vll(n, INF));
        rep(i, n) ds[i][i] = 0;
#include "pattern/range_edge_0.inc"
        rep(i, m)
        {
            ll l = rnd(0, n - 1), r = rnd(l + 1, n), L = rnd(0, n - 1), R = rnd(L + 1, n), w = rnd(0, 9);
            add(l, r, L, R, w);
            rep(x, l, r) rep(y, L, R) chmin(ds[x][y], w);
        }
        rep(k, n) rep(i, n) rep(j, n) chmin(ds[i][j], ds[i][k] + ds[k][j]);
#include "pattern/range_edge_1.inc"
        if (ans != ds[s][t])
            return false;
        rep(v, n) if (d[S + v] != ds[s][v]) return false;
    }
    return true;
}
int main()
{
    if (!re())
    {
        cout << "NG range_edge" << endl;
        return 1;
    }
    if (!fc())
    {
        cout << "NG mst_1" << endl;
        return 1;
    }
    if (!tr())
    {
        cout << "NG acl_5" << endl;
        return 1;
    }
    if (!big())
    {
        cout << "NG grid_bfs_2" << endl;
        return 1;
    }
    if (!dc())
    {
        cout << "NG diff_constraint" << endl;
        return 1;
    }
    rep(it, 4000)
    {
        ll n = rnd(1, 5), m = rnd(0, 6), s = rnd(0, n - 1);
        vvll g(n);
        h.assign(n, {});
        w.assign(n, 0);
        rep(i, n) w[i] = rnd(0, 9);
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(0, 20);
            if (a == b)
                continue;
            g[a].pub(b);
            g[b].pub(a);
            h[a].pub({b, c});
            h[b].pub({a, c});
        }
        L = n + 1;
        cm = 0;
        bt.assign(n, INF);
        go(s, 0, 0, 0);
#include "pattern/state_graph_1.inc"
        if (d != bt)
        {
            cout << "NG state_graph_1" << endl;
            return 1;
        }
        cm = 1;
        bt.assign(n, INF);
        go(s, 0, 0, 0);
        vll d2(n, INF);
        for (ll k = n - 1; k >= 1; k--)
        {
            d2[s] = 0;
            vll e(n, INF);
            rep(u, n) if (d2[u] < INF) for (auto [v, c] : h[u]) chmin(e[v], d2[u] + k * w[u] + c);
            d2 = e;
        }
        d2[s] = 0;
        if (d2 != bt)
        {
            cout << "NG state_graph_1 edge" << endl;
            return 1;
        }
    }
    cout << "ok snippets fix graph" << lf;
    return 0;
}
