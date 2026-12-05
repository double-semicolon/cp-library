// 最大流：s から t へ、辺の容量を守って流せる量の最大（最小カット・二部マッチングにも使う）
#pragma once
#include "../base.h"

struct MaxFlow
{
    struct E
    {
        ll to, cap, rev;
    };
    ll n;
    vector<vector<E>> g;
    vpll pos;
    vll ini;
    explicit MaxFlow(ll n_) : n(n_), g(n_) {}
    ll add_edge(ll u, ll v, ll c)
    {
        ll a = g[u].size(), b = g[v].size();
        if (u == v)
            b++;
        g[u].push_back({v, c, b});
        g[v].push_back({u, 0, a});
        pos.push_back({u, a});
        ini.push_back(c);
        return (ll)pos.size() - 1;
    }
    ll flow(ll s, ll t)
    {
        ll res = 0;
        vll lv(n), it(n), pv(n), pe(n);
        while (true)
        {
            fill(lv.begin(), lv.end(), -1);
            lv[s] = 0;
            queue<ll> que;
            que.push(s);
            while (!que.empty())
            {
                ll u = que.front();
                que.pop();
                for (auto &e : g[u])
                {
                    if (e.cap > 0 && lv[e.to] == -1)
                    {
                        lv[e.to] = lv[u] + 1;
                        que.push(e.to);
                    }
                }
            }
            if (lv[t] == -1)
                break;
            fill(it.begin(), it.end(), 0);
            ll u = s;
            while (true)
            {
                if (u == t)
                {
                    ll f = INF;
                    for (ll x = t; x != s; x = pv[x]) f = min(f, g[pv[x]][pe[x]].cap);
                    for (ll x = t; x != s; x = pv[x])
                    {
                        E &e = g[pv[x]][pe[x]];
                        e.cap -= f;
                        g[e.to][e.rev].cap += f;
                    }
                    res += f;
                    u = s;
                    continue;
                }
                bool adv = false;
                for (ll &i = it[u]; i < (ll)g[u].size(); i++)
                {
                    E &e = g[u][i];
                    if (e.cap > 0 && lv[e.to] == lv[u] + 1)
                    {
                        pv[e.to] = u;
                        pe[e.to] = i;
                        u = e.to;
                        adv = true;
                        break;
                    }
                }
                if (adv)
                    continue;
                if (u == s)
                    break;
                lv[u] = -1;
                u = pv[u];
                it[u]++;
            }
        }
        return res;
    }
    ll used(ll id) const
    {
        return ini[id] - g[pos[id].first][pos[id].second].cap;
    }
    vll cut(ll s) const
    {
        vll vis(n, 0);
        vis[s] = 1;
        vll st = {s};
        while (!st.empty())
        {
            ll u = st.back();
            st.pop_back();
            for (auto &e : g[u])
            {
                if (e.cap > 0 && !vis[e.to])
                {
                    vis[e.to] = 1;
                    st.push_back(e.to);
                }
            }
        }
        return vis;
    }
};
