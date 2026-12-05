// Union-Find：グループの併合と、同じグループかの判定
#pragma once
#include "../base.h"

struct UF
{
    vll par, sz;
    ll cnt;
    explicit UF(ll n) : par(n, -1), sz(n, 1), cnt(n) {}
    ll root(ll x)
    {
        if (par[x] == -1)
            return x;
        return par[x] = root(par[x]);
    }
    bool same(ll x, ll y)
    {
        return root(x) == root(y);
    }
    bool unite(ll x, ll y)
    {
        x = root(x);
        y = root(y);
        if (x == y)
            return false;
        if (sz[x] < sz[y])
            swap(x, y);
        par[y] = x;
        sz[x] += sz[y];
        cnt--;
        return true;
    }
    ll size(ll x)
    {
        return sz[root(x)];
    }
};
