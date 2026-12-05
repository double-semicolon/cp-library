// 2次元累積和：長方形の和
#pragma once
#include "../base.h"

struct CumSum2D
{
    vvll s;
    explicit CumSum2D(const vvll &a)
    {
        ll h = a.size(), w = h ? a[0].size() : 0;
        s.assign(h + 1, vll(w + 1, 0));
        rep(i, h) rep(j, w) s[i + 1][j + 1] = s[i][j + 1] + s[i + 1][j] - s[i][j] + a[i][j];
    }
    ll prod(ll i1, ll j1, ll i2, ll j2) const
    {
        return s[i2][j2] - s[i1][j2] - s[i2][j1] + s[i1][j1];
    }
};
