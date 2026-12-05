// 拡張ユークリッド：ax + by = gcd の解、素数でない mod の逆元、1次合同式、2つの余りの条件
#pragma once
#include "../base.h"

array<ll, 3> ext_gcd(ll a, ll b)
{
    ll x = 1, y = 0, u = 0, v = 1;
    while (b != 0)
    {
        ll q = a / b;
        a -= q * b;
        swap(a, b);
        x -= q * u;
        swap(x, u);
        y -= q * v;
        swap(y, v);
    }
    if (a < 0)
        a = -a, x = -x, y = -y;
    return {a, x, y};
}

ll inv_mod(ll a, ll m)
{
    auto [g, x, y] = ext_gcd(((a % m) + m) % m, m);
    return g == 1 ? ((x % m) + m) % m : -1;
}

ll lin_cong(ll a, ll b, ll m)
{
    a = ((a % m) + m) % m;
    b = ((b % m) + m) % m;
    ll g = gcd(a, m);
    if (b % g != 0)
        return -1;
    a /= g, b /= g, m /= g;
    if (m == 1)
        return 0;
    return (ll)((__int128)b * inv_mod(a, m) % m);
}

pll crt(ll r1, ll m1, ll r2, ll m2)
{
    auto [g, p, q] = ext_gcd(m1, m2);
    if ((r2 - r1) % g != 0)
        return {-1, -1};
    ll l = m1 / g * m2;
    __int128 k = (__int128)((r2 - r1) / g) * p % (m2 / g);
    __int128 x = (r1 + k * m1) % l;
    if (x < 0)
        x += l;
    return {(ll)x, l};
}
