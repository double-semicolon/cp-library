#include "base.h"
mt19937_64 rng(9);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 6), m = rnd(0, 8), s = rnd(0, n - 1);
#include "pattern/dijkstra_custom_0.inc"
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(1, 5), k = rnd(1, 5);
            g[a].pub({b, c, k});
            g[b].pub({a, c, k});
        }
#include "pattern/dijkstra_custom_1.inc"
        ll T = 80;
        vector<vector<char>> reach(T + 1, vector<char>(n, 0));
        reach[0][s] = 1;
        vll best(n, INF);
        rep(tm, T + 1) rep(u, n) if (reach[tm][u])
        {
            best[u] = min(best[u], (ll)tm);
            if (tm + 1 <= T)
                reach[tm + 1][u] = 1;
            for (auto [v, c, k] : g[u])
                if (tm % k == 0 && tm + c <= T)
                    reach[tm + c][v] = 1;
        }
        if (best != dist)
        {
            cout << "NG" << endl;
            return 1;
        }
    }
    cout << "ok snippets dijkstra custom" << lf;
    return 0;
}
