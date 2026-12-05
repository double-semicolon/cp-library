#include "graph/tree.h"
#include "graph/reroot.h"
mt19937_64 rng(23);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 10);
        vvll g(n);
        rep(i, 1, n)
        {
            ll p = rnd(0, i - 1);
            g[i].pub(p);
            g[p].pub(i);
        }
        Tree t(g, 0);
#include "src/graph/reroot_0.inc"
#include "src/graph/reroot_1.inc"
        rep(v, n)
        {
            ll mx = 0, sm = 0;
            rep(u, n) mx = max(mx, t.dist(u, v)), sm += t.dist(u, v);
            if (far[v] != mx || res[v].s != sm || res[v].c != n)
            {
                cout << "NG reroot card" << endl;
                return 1;
            }
        }
    }
    cout << "ok reroot card" << lf;
}
