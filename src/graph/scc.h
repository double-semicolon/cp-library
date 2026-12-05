// 強連結成分分解：互いに行き来できる頂点どうしをグループにまとめる
#pragma once
#include "../base.h"

struct SCC
{
    ll cnt;
    vll id;
    vvll gs, dag;
    explicit SCC(const vvll &g)
    {
        ll n = g.size();
        vvll rg(n);
        rep(u, n) for (ll v : g[u]) rg[v].push_back(u);
        vll ord, it(n, 0), vis(n, 0);
        rep(s, n)
        {
            if (vis[s])
                continue;
            vis[s] = 1;
            vll st = {s};
            while (!st.empty())
            {
                ll u = st.back();
                if (it[u] < (ll)g[u].size())
                {
                    ll v = g[u][it[u]++];
                    if (!vis[v])
                    {
                        vis[v] = 1;
                        st.push_back(v);
                    }
                }
                else
                {
                    ord.push_back(u);
                    st.pop_back();
                }
            }
        }
        id.assign(n, -1);
        cnt = 0;
        for (ll i = n - 1; i >= 0; i--)
        {
            ll s = ord[i];
            if (id[s] != -1)
                continue;
            id[s] = cnt;
            vll st = {s};
            while (!st.empty())
            {
                ll u = st.back();
                st.pop_back();
                for (ll v : rg[u])
                {
                    if (id[v] != -1)
                        continue;
                    id[v] = cnt;
                    st.push_back(v);
                }
            }
            cnt++;
        }
        gs.assign(cnt, vll());
        dag.assign(cnt, vll());
        rep(v, n) gs[id[v]].push_back(v);
        rep(u, n) for (ll v : g[u]) if (id[u] != id[v]) dag[id[u]].push_back(id[v]);
        for (auto &e : dag)
        {
            sort(e.begin(), e.end());
            e.erase(unique(e.begin(), e.end()), e.end());
        }
    }
};
