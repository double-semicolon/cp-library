// BFS：辺の重みが無いグラフの最短距離
#pragma once
#include "../base.h"

vll bfs(const vvll &g, const vll &starts)
{
    vll d(g.size(), -1);
    qll q;
    for (ll s : starts)
    {
        if (d[s] != -1)
            continue;
        d[s] = 0;
        q.push(s);
    }
    while (!q.empty())
    {
        ll u = q.front();
        q.pop();
        for (ll v : g[u])
        {
            if (d[v] != -1)
                continue;
            d[v] = d[u] + 1;
            q.push(v);
        }
    }
    return d;
}
