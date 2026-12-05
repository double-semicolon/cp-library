// ダイクストラ法：辺の重みが 0 以上のグラフの最短距離と経路
#pragma once
#include "../base.h"

pair<vll, vll> dijkstra_prev(const vvpll &g, ll s)
{
    ll n = g.size();
    vll d(n, INF), prev(n, -1);
    priority_queue<pll, vpll, greater<pll>> q;
    d[s] = 0;
    q.push({0, s});
    while (!q.empty())
    {
        auto [c, u] = q.top();
        q.pop();
        if (c > d[u])
            continue;
        for (auto [v, w] : g[u])
        {
            if (d[u] + w < d[v])
            {
                d[v] = d[u] + w;
                prev[v] = u;
                q.push({d[v], v});
            }
        }
    }
    return {d, prev};
}

vll dijkstra(const vvpll &g, ll s)
{
    return dijkstra_prev(g, s).first;
}

vll restore_path(const vll &prev, ll s, ll t)
{
    vll path;
    for (ll u = t; u != -1; u = prev[u])
    {
        path.push_back(u);
        if (u == s)
        {
            reverse(path.begin(), path.end());
            return path;
        }
    }
    return vll();
}
