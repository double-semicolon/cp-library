// 重み付き Union-Find：2つの値の差（WUF）や xor（XUF）の条件を足していき、矛盾と差を調べる
#pragma once
#include "../base.h"

struct WUF
{
    vll par, sz, pot;
    explicit WUF(ll n) : par(n, -1), sz(n, 1), pot(n, 0) {}
    ll root(ll x)
    {
        if (par[x] == -1)
            return x;
        ll r = root(par[x]);
        pot[x] += pot[par[x]];
        return par[x] = r;
    }
    bool same(ll x, ll y)
    {
        return root(x) == root(y);
    }
    ll weight(ll x)
    {
        root(x);
        return pot[x];
    }
    ll diff(ll x, ll y)
    {
        return weight(y) - weight(x);
    }
    bool unite(ll x, ll y, ll w)
    {
        w += weight(x) - weight(y);
        x = root(x);
        y = root(y);
        if (x == y)
            return w == 0;
        if (sz[x] < sz[y])
        {
            swap(x, y);
            w = -w;
        }
        par[y] = x;
        sz[x] += sz[y];
        pot[y] = w;
        return true;
    }
    ll size(ll x)
    {
        return sz[root(x)];
    }
};

struct XUF
{
    vll par, sz, pot;
    explicit XUF(ll n) : par(n, -1), sz(n, 1), pot(n, 0) {}
    ll root(ll x)
    {
        if (par[x] == -1)
            return x;
        ll r = root(par[x]);
        pot[x] ^= pot[par[x]];
        return par[x] = r;
    }
    bool same(ll x, ll y)
    {
        return root(x) == root(y);
    }
    ll weight(ll x)
    {
        root(x);
        return pot[x];
    }
    ll diff(ll x, ll y)
    {
        return weight(x) ^ weight(y);
    }
    bool unite(ll x, ll y, ll w)
    {
        w ^= weight(x) ^ weight(y);
        x = root(x);
        y = root(y);
        if (x == y)
            return w == 0;
        if (sz[x] < sz[y])
            swap(x, y);
        par[y] = x;
        sz[x] += sz[y];
        pot[y] = w;
        return true;
    }
    ll size(ll x)
    {
        return sz[root(x)];
    }
};
