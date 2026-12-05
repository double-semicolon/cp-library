// トポロジカルソート：どの辺も「前から後ろ」を向くような頂点の並び
#pragma once
#include "../base.h"

vll topo_sort(const vvll &g)
{
    ll n = g.size();
    vll deg(n, 0), ord;
    rep(u, n) for (ll v : g[u]) deg[v]++;
    priority_queue<ll, vll, greater<ll>> q;
    rep(v, n) if (deg[v] == 0) q.push(v);
    while (!q.empty())
    {
        ll u = q.top();
        q.pop();
        ord.push_back(u);
        for (ll v : g[u])
            if (--deg[v] == 0)
                q.push(v);
    }
    return ord;
}
