#include "graph/uf.h"
#include "graph/wuf.h"
#include "graph/bfs.h"
#include "graph/bfs01.h"
#include "graph/dijkstra.h"
#include "graph/bellman_ford.h"
#include "graph/warshall_floyd.h"

mt19937_64 rng(5);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cerr << "NG " << s << endl;
    exit(1);
}

void t_grid()
{
    rep(it, 1500)
    {
        ll h = rnd(1, 6), w = rnd(1, 6);
        vs s(h, string(w, '.'));
        rep(i, h) rep(j, w) if (rnd(0, 2) == 0) s[i][j] = '#';
        ll sy = rnd(0, h - 1), sx = rnd(0, w - 1);
        s[sy][sx] = '.';
        vvll e(h, vll(w, INF)), e2(h, vll(w, INF));
        e[sy][sx] = e2[sy][sx] = 0;
        rep(z, h * w + 1) rep(y, h) rep(x, w)
        {
            rep(i, -2, 3) rep(j, -2, 3)
            {
                ll ny = y + i, nx = x + j;
                if (ny < 0 || ny >= h || nx < 0 || nx >= w || s[ny][nx] == '#')
                    continue;
                if (abs(i) + abs(j) == 1)
                {
                    if (e[y][x] != INF)
                        e[ny][nx] = min(e[ny][nx], e[y][x] + 1);
                    if (e2[y][x] != INF)
                        e2[ny][nx] = min(e2[ny][nx], e2[y][x]);
                }
                if (e2[y][x] != INF)
                    e2[ny][nx] = min(e2[ny][nx], e2[y][x] + 1);
            }
        }
        {
#include "pattern/grid_bfs_0.inc"
            rep(y, h) rep(x, w) if (d[y][x] != (e[y][x] == INF ? -1 : e[y][x])) fail("grid bfs");
        }
        {
            const vll dy = {0, 1, 0, -1}, dx = {1, 0, -1, 0};
#include "pattern/grid_bfs_1.inc"
            if (d != e2)
                fail("grid 01");
        }
    }
}

void t_state()
{
    rep(it, 1500)
    {
        ll n = rnd(1, 7), m = rnd(0, 12), s = rnd(0, n - 1), t = rnd(0, n - 1);
        string inp;
        vvll g0(n);
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            g0[a].pub(b);
            inp += to_string(a + 1) + " " + to_string(b + 1) + "\n";
        }
        ll exp = -1;
        vll cur(n, 0);
        cur[s] = 1;
        rep(st, 3 * n + 3)
        {
            if (st % 3 == 0 && cur[t])
            {
                exp = st;
                break;
            }
            vll nx(n, 0);
            rep(u, n) if (cur[u]) for (ll v : g0[u]) nx[v] = 1;
            cur = nx;
        }
        istringstream in(inp);
#define cin in
#include "pattern/state_graph_0.inc"
#undef cin
        if (ans != exp)
            fail("state");
    }
}

void t_multi()
{
    rep(it, 1500)
    {
        ll n = rnd(1, 8);
        vll st;
        ll k = rnd(1, 3);
        rep(i, k) st.pub(rnd(0, n - 1));
#include "pattern/multi_source_0.inc"
        ll m = rnd(0, 12);
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(0, 9);
            g[a].pub({b, c});
            g[b].pub({a, c});
        }
        vvpll g0 = g;
#include "pattern/multi_source_1.inc"
        rep(v, n)
        {
            ll best = INF;
            for (ll s : st)
                best = min(best, dijkstra(g0, s)[v]);
            if (d[v] != best)
                fail("multi");
        }
    }
}

void t_two()
{
    rep(it, 1500)
    {
        ll n = rnd(1, 8), m = rnd(0, 14), s = rnd(0, n - 1), t = rnd(0, n - 1);
        string inp;
        rep(i, m) inp += to_string(rnd(1, n)) + " " + to_string(rnd(1, n)) + " " + to_string(rnd(0, 9)) + "\n";
        istringstream in(inp);
#define cin in
#include "pattern/two_ends_0.inc"
#undef cin
        rep(v, n) if (dt[v] != dijkstra(g, v)[t]) fail("two dt");
        if (ds != dijkstra(g, s))
            fail("two ds");
    }
}

void t_count()
{
    rep(it, 1500)
    {
        ll n = rnd(1, 7), m = rnd(0, 12), s = rnd(0, n - 1);
        vvpll g(n);
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(1, 3);
            g[a].pub({b, c});
            if (it % 2)
                g[b].pub({a, c});
        }
        vll e = dijkstra(g, s), cnt(n, 0), vis(n, 0);
        auto dfs = [&](auto &&f, ll u, ll len) -> void
        {
            if (len == e[u])
                cnt[u]++;
            vis[u] = 1;
            for (auto [v, w] : g[u])
                if (!vis[v])
                    f(f, v, len + w);
            vis[u] = 0;
        };
        dfs(dfs, s, 0);
        const ll P = 1000000007;
#include "pattern/shortest_count_0.inc"
        if (c != cnt)
            fail("count");
    }
}

void t_rev()
{
    rep(it, 1500)
    {
        ll n = rnd(1, 8), m = rnd(0, 12);
        vll a(m), b(m);
        rep(i, m) a[i] = rnd(0, n - 1), b[i] = rnd(0, n - 1);
        vll exp(m);
        rep(i, m)
        {
            vll id(n);
            iota(all(id), 0);
            rep(j, i + 1, m)
            {
                ll x = id[a[j]], y = id[b[j]];
                rep(k, n) if (id[k] == y) id[k] = x;
            }
            ll c = 0;
            rep(x, n) rep(y, x + 1, n) c += id[x] != id[y];
            exp[i] = c;
        }
        ostringstream os;
        auto old = cout.rdbuf(os.rdbuf());
#include "pattern/uf_reverse_0.inc"
        cout.rdbuf(old);
        if (ans != exp)
            fail("rev");
        string want;
        rep(i, m) want += to_string(exp[i]) + "\n";
        if (os.str() != want)
            fail("rev out");
    }
}

void t_skip()
{
    rep(it, 1500)
    {
        ll n = rnd(0, 12);
        vll u1(n + 1, 0), u2(n + 1, 0);
        auto first = [&](vll &u, ll x)
        {
            while (x < n && u[x])
                x++;
            return x;
        };
#include "pattern/uf_skip_0.inc"
#include "pattern/uf_skip_2.inc"
        rep(q, 30)
        {
            ll x = rnd(0, n);
            {
                ll exp = first(u1, x);
#include "pattern/uf_skip_1.inc"
                if (p != exp)
                    fail("skip set");
                if (exp < n)
                    u1[exp] = 1;
            }
            if (rnd(0, 2))
            {
                ll exp = first(u2, x);
#include "pattern/uf_skip_3.inc"
                if (p != exp)
                    fail("skip arr");
                if (exp < n)
                    u2[exp] = 1;
            }
            else
            {
                ll l = rnd(0, n), r = rnd(l, n);
                rep(i, l, r) u2[i] = 1;
#include "pattern/uf_skip_4.inc"
            }
            rep(i, n + 1) if (find(i) != first(u2, i)) fail("skip state");
        }
    }
}

void t_mst()
{
    ll con = 0;
    rep(it, 1500)
    {
        ll n = rnd(1, 6), m = rnd(0, 9);
        vll ea(m), eb(m), ec(m);
        string inp;
        rep(i, m)
        {
            ea[i] = rnd(0, n - 1), eb[i] = rnd(0, n - 1), ec[i] = rnd(-5, 9);
            inp += to_string(ea[i] + 1) + " " + to_string(eb[i] + 1) + " " + to_string(ec[i]) + "\n";
        }
        ll best = INF;
        rep(bit, 1LL << m)
        {
            if (popcnt(bit) != n - 1)
                continue;
            vll id(n);
            iota(all(id), 0);
            ll tot = 0;
            rep(j, m) if (bit >> j & 1)
            {
                tot += ec[j];
                ll x = id[ea[j]], y = id[eb[j]];
                rep(k, n) if (id[k] == y) id[k] = x;
            }
            bool ok = true;
            rep(k, n) if (id[k] != id[0]) ok = false;
            if (ok)
                best = min(best, tot);
        }
        istringstream in(inp);
#define cin in
#include "pattern/mst_0.inc"
#undef cin
        if ((best == INF) != (uf.cnt > 1))
            fail("mst cnt");
        if (best != INF)
        {
            con++;
            if (res != best)
                fail("mst");
        }
    }
    if (con < 300)
        fail("mst few");
}

void t_uf()
{
    rep(it, 1500)
    {
        ll n = rnd(1, 8), m = rnd(0, 10);
        vll A(m), B(m), w(n);
        rep(i, m) A[i] = rnd(0, n - 1), B[i] = rnd(0, n - 1);
        rep(i, n) w[i] = rnd(-9, 9);
        vll id(n);
        iota(all(id), 0);
        {
#include "src/graph/uf_0.inc"
            vll val = w;
            rep(i, m)
            {
                ll a = A[i], b = B[i];
                ll x = id[a], y = id[b];
                rep(k, n) if (id[k] == y) id[k] = x;
#include "src/graph/uf_4.inc"
                rep(v, n)
                {
                    ll s = 0;
                    rep(k, n) if (id[k] == id[v]) s += w[k];
                    if (val[uf.root(v)] != s)
                        fail("uf val");
                }
            }
            vll a = A, b = B;
#include "src/graph/uf_2.inc"
#include "src/graph/uf_3.inc"
            rep(v, n)
            {
                ll c = 0;
                rep(i, m) c += id[A[i]] == id[v];
                if (ec[uf.root(v)] != c)
                    fail("uf ec");
                vll mem;
                rep(k, n) if (id[k] == id[v]) mem.pub(k);
                if (gs[uf.root(v)] != mem)
                    fail("uf gs");
            }
        }
        {
            UF uf(n);
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
#include "src/graph/uf_1.inc"
            if (!f || s < 1 || c < 1 || r < 0)
                fail("uf calls");
        }
    }
}

void t_usage()
{
    rep(it, 500)
    {
        ll n = rnd(1, 8), m = rnd(0, 12), s = rnd(0, n - 1), t = rnd(0, n - 1);
        string inp, inpw;
        vvll g0(n);
        vvpll gu(n), gd(n);
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(0, 9);
            g0[a].pub(b);
            g0[b].pub(a);
            gu[a].pub({b, c});
            gu[b].pub({a, c});
            gd[a].pub({b, c - 3});
            inp += to_string(a + 1) + " " + to_string(b + 1) + "\n";
            inpw += to_string(a + 1) + " " + to_string(b + 1) + " " + to_string(c) + "\n";
        }
        {
            istringstream in(inp);
#define cin in
#include "src/graph/bfs_0.inc"
#undef cin
#include "src/graph/bfs_1.inc"
            if (d != bfs(g0, {s}))
                fail("usage bfs");
        }
        {
            istringstream in(inpw);
#define cin in
#include "src/graph/dijkstra_0.inc"
#undef cin
            vll e = dijkstra(gu, s);
            {
#include "src/graph/dijkstra_1.inc"
                if (d != e)
                    fail("usage dijkstra");
            }
            {
#include "src/graph/dijkstra_2.inc"
                if (d != e || (e[t] == INF) != path.empty() || (ll)prev.size() != n)
                    fail("usage dijkstra_prev");
            }
        }
        {
            string inpn;
            istringstream is0(inpw);
            rep(i, m)
            {
                ll a, b, c;
                is0 >> a >> b >> c;
                inpn += to_string(a) + " " + to_string(b) + " " + to_string(c - 3) + "\n";
            }
            istringstream in(inpn);
#define cin in
#include "src/graph/bellman_ford_0.inc"
#undef cin
            if (d != bellman_ford(gd, s))
                fail("usage bellman");
        }
        {
            istringstream in(inpw);
#define cin in
#include "src/graph/warshall_floyd_0.inc"
#undef cin
            rep(i, n) if (d[i] != dijkstra(gu, i)) fail("usage wf");
            ll a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(0, 9);
            gu[a].pub({b, c});
            gu[b].pub({a, c});
#include "src/graph/warshall_floyd_1.inc"
            rep(i, n) if (d[i] != dijkstra(gu, i)) fail("usage wf add");
            vvll d2(n, vll(n, INF));
            rep(i, n) d2[i][i] = 0;
            rep(u, n) for (auto [v, w] : gu[u]) chmin(d2[u][v], w);
            swap(d, d2);
#include "src/graph/warshall_floyd_2.inc"
            if (d != d2)
                fail("usage wf loop");
        }
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1), w = rnd(0, 1);
#include "src/graph/bfs01_0.inc"
            if (d[s] != 0 || (s == a && b != a && d[b] != w) || (s != a && d[a] != INF))
                fail("usage bfs01");
        }
        {
#include "src/graph/wuf_0.inc"
            ll x = rnd(0, n - 1), y = rnd(0, n - 1), w = x == y ? 0 : rnd(-5, 5);
#include "src/graph/wuf_1.inc"
            if (!ok || !f || d != w)
                fail("usage wuf");
        }
    }
}

int main()
{
    t_grid();
    t_state();
    t_multi();
    t_two();
    t_count();
    t_rev();
    t_skip();
    t_mst();
    t_uf();
    t_usage();
    cout << "ok snippets" << lf;
    return 0;
}
