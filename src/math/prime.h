// 素数まわり：素数判定・素因数分解・約数の一覧・n 以下の素数の一覧
#pragma once
#include "../base.h"

bool is_prime(ll n)
{
    if (n < 2)
        return false;
    for (ll p = 2; p * p <= n; p++)
        if (n % p == 0)
            return false;
    return true;
}

vpll factorize(ll n)
{
    vpll res;
    for (ll p = 2; p * p <= n; p++)
    {
        if (n % p != 0)
            continue;
        ll e = 0;
        while (n % p == 0)
        {
            n /= p;
            e++;
        }
        res.push_back({p, e});
    }
    if (n > 1)
        res.push_back({n, 1});
    return res;
}

vll divisors(ll n)
{
    vll a, b;
    for (ll d = 1; d * d <= n; d++)
    {
        if (n % d != 0)
            continue;
        a.push_back(d);
        if (d * d != n)
            b.push_back(n / d);
    }
    a.insert(a.end(), b.rbegin(), b.rend());
    return a;
}

vll primes(ll n)
{
    vll res;
    vector<char> comp(max(n, 1LL) + 1, 0);
    for (ll p = 2; p <= n; p++)
    {
        if (comp[p])
            continue;
        res.push_back(p);
        for (ll q = p * p; q <= n; q += p)
            comp[q] = 1;
    }
    return res;
}
