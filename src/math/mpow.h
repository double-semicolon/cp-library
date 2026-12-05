// 累乗の余り：a の e 乗を mod で割った余り
#pragma once
#include "../base.h"

ll mpow(ll a, ll e, ll mod)
{
    ll r = 1 % mod;
    a %= mod;
    if (a < 0)
        a += mod;
    while (e > 0)
    {
        if (e & 1)
            r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

ll geom_sum(ll a, ll n, ll mod)
{
    ll s = 0, p = 1 % mod, bs = 1 % mod, bp = ((a % mod) + mod) % mod;
    while (n > 0)
    {
        if (n & 1)
        {
            s = (s + p * bs) % mod;
            p = p * bp % mod;
        }
        bs = bs * (1 + bp) % mod;
        bp = bp * bp % mod;
        n >>= 1;
    }
    return s;
}
