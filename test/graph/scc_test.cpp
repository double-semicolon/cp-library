#include "graph/scc.h"

mt19937_64 rng(14);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 8), m = rnd(0, 14);
        vvll g(n), r(n, vll(n, 0));
        rep(i, n) r[i][i] = 1;
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            g[a].push_back(b);
            r[a][b] = 1;
        }
        rep(k, n) rep(i, n) rep(j, n) if (r[i][k] && r[k][j]) r[i][j] = 1;
        SCC s(g);
        set<ll> ids(s.id.begin(), s.id.end());
        if ((ll)ids.size() != s.cnt || *ids.begin() != 0 || *ids.rbegin() != s.cnt - 1)
            fail("scc cnt");
        rep(u, n) rep(v, n) if ((s.id[u] == s.id[v]) != (r[u][v] && r[v][u])) fail("scc id");
        set<pll> a, b;
        rep(u, n) for (ll v : g[u])
        {
            if (s.id[u] > s.id[v])
                fail("scc order");
            if (s.id[u] != s.id[v])
                a.insert({s.id[u], s.id[v]});
        }
        ll tot = 0;
        rep(k, s.cnt)
        {
            for (ll v : s.dag[k])
            {
                if (b.count({k, v}))
                    fail("scc dag dup");
                b.insert({k, v});
            }
            for (ll v : s.gs[k])
                if (s.id[v] != k)
                    fail("scc gs");
            tot += s.gs[k].size();
        }
        if (a != b || tot != n)
            fail("scc dag");
    }
    cout << "ok SCC" << lf;
    return 0;
}
