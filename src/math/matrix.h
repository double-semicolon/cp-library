// 行列の掛け算と累乗（余りつき）
#pragma once
#include "../base.h"

vvll mat_mul(const vvll &a, const vvll &b, ll mod)
{
    ll n = a.size(), k = b.size(), m = k ? b[0].size() : 0;
    vvll c(n, vll(m, 0));
    rep(i, n) rep(l, k)
    {
        if (a[i][l] == 0)
            continue;
        rep(j, m) c[i][j] = (c[i][j] + a[i][l] * b[l][j]) % mod;
    }
    return c;
}

vvll mat_pow(vvll a, ll e, ll mod)
{
    ll n = a.size();
    vvll r(n, vll(n, 0));
    rep(i, n) r[i][i] = 1 % mod;
    while (e > 0)
    {
        if (e & 1)
            r = mat_mul(r, a, mod);
        a = mat_mul(a, a, mod);
        e >>= 1;
    }
    return r;
}
