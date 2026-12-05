#include "graph/lowlink.h"
#include "graph/uf.h"

mt19937_64 rng(53);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

ll comps(ll n, const vpll &es, ll skip_e, ll skip_v)
{
    UF uf(n);
    rep(i, (ll)es.size())
    {
        auto [a, b] = es[i];
        if (i == skip_e || a == skip_v || b == skip_v)
            continue;
        uf.unite(a, b);
    }
    return uf.cnt - (skip_v != -1 ? 1 : 0);
}

int main()
{
    ll nb = 0, nc = 0;
    rep(it, 20000)
    {
        ll n = rnd(1, 9), m = rnd(0, it % 3 == 0 ? n : 2 * n);
        vpll es;
        vvll g(n);
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1);
            if (a == b && it % 4)
                continue;
            es.push_back({a, b});
            g[a].push_back(b);
            if (a != b)
                g[b].push_back(a);
        }
        LowLink lk(g);
        ll base = comps(n, es, -1, -1);
        vpll br;
        rep(i, (ll)es.size()) if (comps(n, es, i, -1) > base) br.push_back({min(es[i].first, es[i].second), max(es[i].first, es[i].second)});
        vpll got = lk.bridges;
        sort(br.begin(), br.end());
        sort(got.begin(), got.end());
        if (br != got)
            fail("bridges");
        nb += br.size();
        rep(v, n)
        {
            ll d = comps(n, es, -1, v) - base;
            if (lk.cut[v] != d)
                fail("cut");
            if (d >= 1)
                nc++;
        }
    }
    if (nb < 3000 || nc < 3000)
        fail("few");
    cout << "ok LowLink" << lf;
    return 0;
}
