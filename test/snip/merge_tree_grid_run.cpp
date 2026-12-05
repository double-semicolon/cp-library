#include "base.h"
#include "graph/tree.h"
mt19937_64 rng(67);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
#define CHK(c) if (!(c)) { cout << "NG " << #c << endl; return 1; }
int main()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 10);
        vvll g(n);
        vll pm(n);
        iota(all(pm), 0);
        shuffle(all(pm), rng);
        rep(v, 1, n)
        {
            ll p = rnd(0, v - 1);
            g[pm[p]].pub(pm[v]);
            g[pm[v]].pub(pm[p]);
        }
        ll root = rnd(0, n - 1);
        Tree t(g, root);
        vll c(n);
        rep(v, n) c[v] = rnd(0, 4);
#include "pattern/merge_small_1.inc"
        rep(v, n)
        {
            set<ll> st;
            rep(u, n) if (t.in[v] <= t.in[u] && t.in[u] < t.out[v]) st.insert(c[u]);
            CHK((ll)st.size() == ans[v]);
        }
    }
    rep(it, 5000)
    {
        ll h = rnd(1, 6), w = rnd(1, 6);
        vs s(h, string(w, '.'));
        rep(i, h) rep(j, w) if (rnd(0, 3) == 0) s[i][j] = '#';
#include "pattern/grid_run_0.inc"
        rep(i, h) rep(j, w)
        {
            ll a = 0, b = 0, c2 = 0, d = 0;
            for (ll y = j; y >= 0 && s[i][y] == '.'; y--) a++;
            for (ll y = j; y < w && s[i][y] == '.'; y++) b++;
            for (ll x = i; x >= 0 && s[x][j] == '.'; x--) c2++;
            for (ll x = i; x < h && s[x][j] == '.'; x++) d++;
            CHK(a == le[i][j] && b == ri[i][j] && c2 == up[i][j] && d == dw[i][j]);
        }
    }
    cout << "ok snippets merge on tree, grid_run" << lf;
    return 0;
}
