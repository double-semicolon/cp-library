// 根付き木：親・深さ・部分木・LCA・2頂点間の距離
#pragma once
#include "../base.h"

struct Tree
{
    ll n, lg;
    vll par, dep, wdep, sz, in, out, ord;
    vvll anc;
    explicit Tree(const vvpll &g, ll root = 0)
    {
        build(g, root);
    }
    explicit Tree(const vvll &g, ll root = 0)
    {
        vvpll h(g.size());
        rep(u, (ll)g.size()) for (ll v : g[u]) h[u].push_back({v, 1});
        build(h, root);
    }
    void build(const vvpll &g, ll root)
    {
        n = g.size();
        par.assign(n, -1);
        dep.assign(n, -1);
        wdep.assign(n, 0);
        sz.assign(n, 0);
        in.assign(n, -1);
        out.assign(n, -1);
        ord.clear();
        dep[root] = 0;
        vll st = {root};
        while (!st.empty())
        {
            ll u = st.back();
            st.pop_back();
            in[u] = ord.size();
            sz[u] = 1;
            ord.push_back(u);
            for (auto [v, w] : g[u])
            {
                if (v == par[u])
                    continue;
                par[v] = u;
                dep[v] = dep[u] + 1;
                wdep[v] = wdep[u] + w;
                st.push_back(v);
            }
        }
        for (ll i = (ll)ord.size() - 1; i >= 1; i--)
            sz[par[ord[i]]] += sz[ord[i]];
        for (ll v : ord) out[v] = in[v] + sz[v];
        lg = 1;
        while ((1LL << lg) < n)
            lg++;
        anc.assign(lg, vll(n, root));
        rep(v, n) if (par[v] != -1) anc[0][v] = par[v];
        rep(k, lg - 1) rep(v, n) anc[k + 1][v] = anc[k][anc[k][v]];
    }
    ll up(ll v, ll k) const
    {
        if (k > dep[v])
            return -1;
        rep(i, lg) if (k >> i & 1) v = anc[i][v];
        return v;
    }
    ll lca(ll u, ll v) const
    {
        if (dep[u] < dep[v])
            swap(u, v);
        u = up(u, dep[u] - dep[v]);
        if (u == v)
            return u;
        for (ll i = lg - 1; i >= 0; i--)
        {
            if (anc[i][u] != anc[i][v])
            {
                u = anc[i][u];
                v = anc[i][v];
            }
        }
        return par[u];
    }
    ll dist(ll u, ll v) const
    {
        return wdep[u] + wdep[v] - 2 * wdep[lca(u, v)];
    }
    ll jump(ll u, ll v, ll k) const
    {
        ll c = lca(u, v), a = dep[u] - dep[c], b = dep[v] - dep[c];
        if (k < 0 || k > a + b)
            return -1;
        return k <= a ? up(u, k) : up(v, a + b - k);
    }
    bool in_sub(ll r, ll v) const
    {
        return in[r] <= in[v] && in[v] < out[r];
    }
};
