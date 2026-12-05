#include "graph/maxflow.h"
mt19937_64 rng(5);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 5000)
    {
        ll L = rnd(1, 6), R = rnd(1, 6);
        vvll ok(L, vll(R, 0));
        rep(i, L) rep(j, R) ok[i][j] = rnd(0, 2) == 0;
#include "src/graph/maxflow_1.inc"
        vll dp(1LL << R, -1);
        dp[0] = 0;
        rep(i, L)
        {
            vll nd = dp;
            rep(mk, 1LL << R) if (dp[mk] >= 0) rep(j, R) if (ok[i][j] && !(mk >> j & 1)) nd[mk | 1LL << j] = max(nd[mk | 1LL << j], dp[mk] + 1);
            dp = nd;
        }
        vll ul(L, 0), ur(R, 0);
        bool bad = cnt != *max_element(all(dp)) || (ll)pairs.size() != cnt;
        for (auto [i, j] : pairs)
            if (!ok[i][j] || ul[i]++ || ur[j]++)
                bad = true;
        if (bad)
        {
            cout << "NG" << endl;
            return 1;
        }
    }
    ll n = 3000;
    MaxFlow mf(2 * n + 2);
    rep(i, n) mf.add_edge(2 * n, i, 1), mf.add_edge(n + i, 2 * n + 1, 1);
    rep(i, n) rep(k, 60) mf.add_edge(i, n + rnd(0, n - 1), 1);
    auto t0 = chrono::steady_clock::now();
    ll f = mf.flow(2 * n, 2 * n + 1);
    cout << "ok matching card, big " << f << " " << chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count() << "ms" << lf;
    return 0;
}
