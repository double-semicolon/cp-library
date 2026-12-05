#include "graph/uf.h"
#include "graph/wuf.h"

mt19937_64 rng(11);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

void test_uf()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 12);
        UF uf(n);
        vll id(n);
        iota(id.begin(), id.end(), 0);
        rep(q, 40)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            if (rnd(0, 2) == 0)
            {
                bool f = id[a] != id[b];
                ll x = id[b];
                rep(i, n) if (id[i] == x) id[i] = id[a];
                if (uf.unite(a, b) != f)
                    fail("uf unite");
            }
            if (uf.same(a, b) != (id[a] == id[b]))
                fail("uf same");
            ll c = 0;
            rep(i, n) c += id[i] == id[a];
            if (uf.size(a) != c)
                fail("uf size");
            set<ll> st(id.begin(), id.end());
            if (uf.cnt != (ll)st.size())
                fail("uf cnt");
            if (uf.root(a) != uf.root(uf.root(a)) || !uf.same(a, uf.root(a)))
                fail("uf root");
        }
    }
}

void test_wuf()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 10);
        WUF uf(n);
        vector<vpll> g(n);
        auto pot = [&](ll s)
        {
            vll p(n, INF);
            qll q;
            p[s] = 0;
            q.push(s);
            while (!q.empty())
            {
                ll u = q.front();
                q.pop();
                for (auto [v, w] : g[u])
                    if (p[v] == INF)
                    {
                        p[v] = p[u] + w;
                        q.push(v);
                    }
            }
            return p;
        };
        vll hid(n);
        rep(i, n) hid[i] = rnd(-20, 20);
        rep(q, 40)
        {
            ll x = rnd(0, n - 1), y = rnd(0, n - 1);
            vll p = pot(x);
            if (rnd(0, 1) == 0)
            {
                ll w = rnd(0, 3) ? hid[y] - hid[x] : rnd(-5, 5);
                bool ok = p[y] == INF || p[y] == w;
                if (uf.unite(x, y, w) != ok)
                    fail("wuf unite");
                if (ok && p[y] == INF)
                {
                    g[x].push_back({y, w});
                    g[y].push_back({x, -w});
                }
                p = pot(x);
            }
            if (uf.same(x, y) != (p[y] != INF))
                fail("wuf same");
            if (p[y] != INF && uf.diff(x, y) != p[y])
                fail("wuf diff");
            ll c = 0;
            rep(i, n) c += p[i] != INF;
            if (uf.size(x) != c)
                fail("wuf size");
            if (uf.weight(y) - uf.weight(x) != uf.diff(x, y))
                fail("wuf weight");
        }
    }
}

int main()
{
    test_uf();
    test_wuf();
    cout << "ok UF WUF" << lf;
    return 0;
}
