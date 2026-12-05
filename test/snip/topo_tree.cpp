#include "graph/topo.h"
#include "graph/tree.h"
#include "graph/diameter.h"
#include "graph/doubling.h"
#include "graph/bipartite.h"
mt19937_64 rng(7);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cerr << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 2000)
    {
        {
            ll n = rnd(1, 8), m = rnd(0, 12);
            string inp;
            vvll g0(n);
            rep(i, m)
            {
                ll a = rnd(0, n - 1), b = rnd(0, n - 1);
                if (a >= b)
                    continue;
                g0[a].pub(b);
            }
            m = 0;
            rep(u, n) for (ll v : g0[u]) inp += to_string(u + 1) + " " + to_string(v + 1) + "\n", m++;
            istringstream in(inp);
#define cin in
#include "src/graph/topo_0.inc"
#undef cin
            if ((ll)ord.size() != n)
                fail("topo size");
#include "src/graph/topo_1.inc"
            vll e(n, 0);
            rep(u, n) for (ll v : g0[u]) e[v] = max(e[v], e[u] + 1);
            if (dp != e)
                fail("topo dp");
        }
        {
            ll n = rnd(1, 9);
            string inp;
            rep(i, 1, n) inp += to_string(i + 1) + " " + to_string(rnd(1, i)) + "\n";
            istringstream in(inp);
#define cin in
#include "src/graph/tree_0.inc"
#undef cin
            {
#include "src/graph/tree_1.inc"
                if (dp != t.sz)
                    fail("tree dp");
                vll e = dp;
#include "src/graph/tree_2.inc"
                rep(v, n)
                {
                    ll s = 0;
                    for (ll x = v; x != -1; x = t.par[x])
                        s += e[x];
                    if (dp[v] != s)
                        fail("tree down");
                }
            }
            {
#include "src/graph/diameter_0.inc"
                ll best = 0;
                rep(u, n) rep(v, n) best = max(best, t.dist(u, v));
                if (len != best || t.dist(path[0], path.back()) != len)
                    fail("diameter");
            }
            {
#include "src/graph/bipartite_0.inc"
                if (col.empty())
                    fail("bip empty");
                rep(v, n) if (col[v] != (t.dist(0, v) & 1)) fail("bip col");
            }
        }
        {
            ll n = rnd(1, 8), s = rnd(0, n - 1), k = rnd(0, 60);
            vll to(n);
            rep(i, n) to[i] = rnd(-1, n - 1);
#include "src/graph/doubling_0.inc"
#include "src/graph/doubling_1.inc"
            ll x = s;
            rep(i, k) if (x != -1) x = to[x];
            if (v != x)
                fail("doubling");
        }
    }
    cout << "ok snippets2" << lf;
}
