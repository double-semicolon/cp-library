#include "graph/tree.h"
mt19937_64 rng(123);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    ll bell[9] = {1, 1, 2, 5, 15, 52, 203, 877, 4140};
    rep(n, 1, 9)
    {
#include "pattern/partition_enum_0.inc"
        if (cnt != bell[n])
            fail("partition");
    }
    rep(it, 3000)
    {
        ll N = rnd(1, 9), one = it % 2, n = N + one;
        vvll g(n);
        rep(i, 1, N)
        {
            ll j = rnd(0, i - 1);
            g[i + one].pub(j + one);
            g[j + one].pub(i + one);
        }
        Tree t(g, one);
        vector<array<ll, 3>> ops;
        rep(q, 8) ops.push_back({rnd(one, n - 1), rnd(one, n - 1), rnd(-5, 5)});
        vll be(n, 0), bv(n, 0);
        for (auto [u, v, x] : ops)
        {
            ll c = t.lca(u, v);
            for (ll a = u; a != c; a = t.par[a]) be[a] += x, bv[a] += x;
            for (ll a = v; a != c; a = t.par[a]) be[a] += x, bv[a] += x;
            bv[c] += x;
        }
        {
#include "src/graph/tree_4.inc"
            for (auto [u, v, x] : ops) add_path(u, v, x);
#include "src/graph/tree_6.inc"
            rep(v, one, n) if (v != one && d[v] != be[v]) fail("path edge");
        }
        {
#include "src/graph/tree_5.inc"
            for (auto [u, v, x] : ops) add_path(u, v, x);
#include "src/graph/tree_6.inc"
            rep(v, one, n) if (d[v] != bv[v]) fail("path vertex");
        }
    }
    cout << "ok snippets o" << lf;
    return 0;
}
