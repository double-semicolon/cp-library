// 木の直径：一番遠い2頂点の距離と、その間の道
#pragma once
#include "../base.h"

pair<ll, vll> diameter(const vvpll &g)
{
    ll n = g.size();
    if (n == 0)
        return {0, vll()};
    vll d(n), par(n);
    auto far = [&](ll s)
    {
        d.assign(n, 0);
        par.assign(n, -1);
        vll st = {s};
        ll best = s;
        while (!st.empty())
        {
            ll u = st.back();
            st.pop_back();
            if (d[u] > d[best])
                best = u;
            for (auto [v, w] : g[u])
            {
                if (v == par[u])
                    continue;
                d[v] = d[u] + w;
                par[v] = u;
                st.push_back(v);
            }
        }
        return best;
    };
    ll s = 0;
    while (s + 1 < n && g[s].empty())
        s++;
    ll a = far(s);
    ll b = far(a);
    vll path;
    for (ll v = b; v != -1; v = par[v])
        path.push_back(v);
    return {d[b], path};
}

pair<ll, vll> diameter(const vvll &g)
{
    vvpll h(g.size());
    rep(u, (ll)g.size()) for (ll v : g[u]) h[u].push_back({v, 1});
    return diameter(h);
}
