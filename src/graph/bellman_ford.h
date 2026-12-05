// ベルマン・フォード法：負の重みの辺があるグラフの最短距離
#pragma once
#include "../base.h"

vll bellman_ford(const vvpll &g, ll s)
{
    ll n = g.size();
    vll d(n, INF);
    d[s] = 0;
    rep(i, 2 * n)
    {
        bool upd = false;
        rep(u, n)
        {
            if (d[u] == INF)
                continue;
            for (auto [v, w] : g[u])
            {
                ll nd = d[u] == -INF ? -INF : d[u] + w;
                if (nd < d[v])
                {
                    d[v] = i >= n - 1 ? -INF : nd;
                    upd = true;
                }
            }
        }
        if (!upd)
            break;
    }
    return d;
}
