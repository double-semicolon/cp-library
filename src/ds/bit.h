// BIT：1点加算・区間和
#pragma once
#include "../base.h"

struct BIT
{
    ll n;
    vll d;
    explicit BIT(ll n_) : n(n_), d(n_ + 1, 0) {}
    void add(ll p, ll x)
    {
        assert(0 <= p && p < n);
        for (p++; p <= n; p += p & -p)
            d[p] += x;
    }
    ll pre(ll r) const
    {
        assert(0 <= r && r <= n);
        ll s = 0;
        for (; r > 0; r -= r & -r)
            s += d[r];
        return s;
    }
    ll prod(ll l, ll r) const
    {
        assert(l <= r);
        return pre(r) - pre(l);
    }
    ll get(ll p) const { return prod(p, p + 1); }
    ll lower_bound(ll w) const
    {
        ll p = 0, k = 1;
        while (k * 2 <= n)
            k *= 2;
        for (; k > 0; k >>= 1)
            if (p + k <= n && d[p + k] < w)
            {
                p += k;
                w -= d[p];
            }
        return p;
    }
};
