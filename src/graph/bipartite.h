// 二部グラフ判定：隣どうしが違う色になるように2色で塗る
#pragma once
#include "../base.h"

vll bipartite(const vvll &g)
{
    ll n = g.size();
    vll col(n, -1);
    rep(s, n)
    {
        if (col[s] != -1)
            continue;
        col[s] = 0;
        vll st = {s};
        while (!st.empty())
        {
            ll u = st.back();
            st.pop_back();
            for (ll v : g[u])
            {
                if (col[v] == col[u])
                    return vll();
                if (col[v] == -1)
                {
                    col[v] = 1 - col[u];
                    st.push_back(v);
                }
            }
        }
    }
    return col;
}
