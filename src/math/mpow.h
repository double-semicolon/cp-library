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
