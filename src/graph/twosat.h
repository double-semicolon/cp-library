// 2-SAT：「2つのうち少なくとも一方は成り立つ」という条件を全部満たす、true / false の決め方
#pragma once
#include "scc.h"

struct TwoSat
{
    ll n;
    vvll g;
    vll ans;
    explicit TwoSat(ll n_) : n(n_), g(2 * n_) {}
    void add(ll i, bool f, ll j, bool h)
    {
        g[2 * i + (f ? 0 : 1)].push_back(2 * j + (h ? 1 : 0));
        g[2 * j + (h ? 0 : 1)].push_back(2 * i + (f ? 1 : 0));
    }
    bool solve()
    {
        SCC s(g);
        ans.assign(n, 0);
        rep(i, n)
        {
            if (s.id[2 * i] == s.id[2 * i + 1])
                return false;
            ans[i] = s.id[2 * i] < s.id[2 * i + 1];
        }
        return true;
    }
};
