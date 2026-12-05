// 橋と関節点：取り除くとグラフが分かれてしまう辺と頂点
#pragma once
#include "../base.h"

struct LowLink
{
    ll n;
    vll ord, low, par, cut;
    vpll bridges;
    explicit LowLink(const vvll &g) : n(g.size())
    {
        ord.assign(n, -1);
        low.assign(n, 0);
        par.assign(n, -1);
        cut.assign(n, 0);
        vll it(n, 0), skipped(n, 0);
        ll k = 0;
        rep(r, n)
        {
            if (ord[r] != -1)
                continue;
            ord[r] = low[r] = k++;
            cut[r] = -1;
            vll st = {r};
            while (!st.empty())
            {
                ll u = st.back();
                if (it[u] < (ll)g[u].size())
                {
                    ll v = g[u][it[u]++];
                    if (v == par[u] && !skipped[u])
                    {
                        skipped[u] = 1;
                        continue;
                    }
                    if (ord[v] == -1)
                    {
                        par[v] = u;
                        ord[v] = low[v] = k++;
                        st.push_back(v);
                    }
                    else
                    {
                        low[u] = min(low[u], ord[v]);
                    }
                }
                else
                {
                    st.pop_back();
                    ll p = par[u];
                    if (p == -1)
                        continue;
                    low[p] = min(low[p], low[u]);
                    if (low[u] > ord[p])
                        bridges.push_back({min(p, u), max(p, u)});
                    if (low[u] >= ord[p])
                        cut[p]++;
                }
            }
        }
    }
};
