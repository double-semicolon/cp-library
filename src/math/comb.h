// 二項係数：階乗の表を作り、nCk などを素数で割った余りで求める
#pragma once
#include "mpow.h"

struct Comb
{
    ll mod;
    vll fact, ifact;
    explicit Comb(ll n, ll mod_ = 998244353) : mod(mod_), fact(n + 1, 1), ifact(n + 1, 1)
    {
        rep(i, 1, n + 1) fact[i] = fact[i - 1] * i % mod;
        ifact[n] = mpow(fact[n], mod - 2, mod);
        for (ll i = n; i >= 1; i--)
            ifact[i - 1] = ifact[i] * i % mod;
    }
    ll C(ll n, ll k) const
    {
        if (n < 0 || k < 0 || k > n)
            return 0;
        return fact[n] * ifact[k] % mod * ifact[n - k] % mod;
    }
    ll P(ll n, ll k) const
    {
        if (n < 0 || k < 0 || k > n)
            return 0;
        return fact[n] * ifact[n - k] % mod;
    }
    ll Cbig(ll n, ll k) const
    {
        if (k < 0 || n < k)
            return 0;
        ll r = 1;
        rep(i, k) r = r * ((n - i) % mod) % mod;
        return r * ifact[k] % mod;
    }
    ll H(ll n, ll k) const
    {
        if (n < 0 || k < 0)
            return 0;
        if (k == 0)
            return 1;
        return C(n + k - 1, k);
    }
};
