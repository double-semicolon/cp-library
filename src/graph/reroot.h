// 全方位木 DP：全部の頂点について、そこを根にしたときの木 DP の答え
#pragma once
#include "../base.h"

template <class T, class M, class L, class F>
vector<T> reroot(const vvpll &g, T e, M merge, L lift, F fin)
{
    ll n = g.size();
    if (n == 0)
        return vector<T>();
    ll r = 0;
    while (r + 1 < n && g[r].empty())
        r++;
    vll par(n, -1), pw(n, 0), ord, st = {r};
    while (!st.empty())
    {
        ll u = st.back();
        st.pop_back();
        ord.push_back(u);
        for (auto [v, w] : g[u])
        {
            if (v == par[u])
                continue;
            par[v] = u;
            pw[v] = w;
            st.push_back(v);
        }
    }
    vector<T> down(n, e), acc(n, e), up(n, e), ans(n, e);
    for (ll i = (ll)ord.size() - 1; i >= 0; i--)
    {
        ll v = ord[i];
        down[v] = fin(acc[v], v);
        if (par[v] != -1)
            acc[par[v]] = merge(acc[par[v]], lift(down[v], v, par[v], pw[v]));
    }
    for (ll v : ord)
    {
        vll ch;
        vector<T> cs;
        for (auto [c, w] : g[v])
        {
            if (c == par[v])
                continue;
            ch.push_back(c);
            cs.push_back(lift(down[c], c, v, w));
        }
        ll k = ch.size();
        vector<T> suf(k + 1, e);
        for (ll i = k - 1; i >= 0; i--)
            suf[i] = merge(cs[i], suf[i + 1]);
        T pre = par[v] == -1 ? e : up[v];
        ans[v] = fin(merge(pre, suf[0]), v);
        rep(i, k)
        {
            up[ch[i]] = lift(fin(merge(pre, suf[i + 1]), v), v, ch[i], pw[ch[i]]);
            pre = merge(pre, cs[i]);
        }
    }
    return ans;
}

template <class T, class M, class L, class F>
vector<T> reroot(const vvll &g, T e, M merge, L lift, F fin)
{
    vvpll h(g.size());
    rep(u, (ll)g.size()) for (ll v : g[u]) h[u].push_back({v, 1});
    return reroot<T>(h, e, merge, [&](T x, ll v, ll p, ll) { return lift(x, v, p); }, fin);
}
