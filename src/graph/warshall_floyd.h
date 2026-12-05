// ワーシャル・フロイド法：全ての2頂点間の最短距離
#pragma once
#include "../base.h"

vvll warshall_floyd(vvll d)
{
    ll n = d.size();
    rep(k, n) rep(i, n) rep(j, n)
    {
        if (d[i][k] == INF || d[k][j] == INF)
            continue;
        chmin(d[i][j], d[i][k] + d[k][j]);
    }
    return d;
}

void wf_add_edge(vvll &d, ll u, ll v, ll w)
{
    ll n = d.size();
    rep(i, n) rep(j, n)
    {
        if (d[i][u] == INF || d[v][j] == INF)
            continue;
        chmin(d[i][j], d[i][u] + w + d[v][j]);
    }
}
