// 01-BFS：辺の重みが 0 か 1 のグラフの最短距離
#pragma once
#include "../base.h"

vll bfs01(const vvpll &g, ll s)
{
    vll d(g.size(), INF);
    dqll q;
    d[s] = 0;
    q.push_back(s);
    while (!q.empty())
    {
        ll u = q.front();
        q.pop_front();
        for (auto [v, w] : g[u])
        {
            if (d[u] + w < d[v])
            {
                d[v] = d[u] + w;
                if (w == 0)
                    q.push_front(v);
                else
                    q.push_back(v);
            }
        }
    }
    return d;
}
