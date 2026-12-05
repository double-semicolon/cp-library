// セグメント木：1点更新・区間取得
#pragma once
#include "../base.h"

template <class M>
struct SegTree
{
    using S = typename M::S;
    ll n, sz, lg;
    vector<S> d;

    SegTree() : SegTree(0) {}
    explicit SegTree(ll n_) : SegTree(vector<S>(n_, M::e())) {}
    explicit SegTree(const vector<S> &v) : n((ll)v.size())
    {
        lg = 0;
        while ((1LL << lg) < n)
            lg++;
        sz = 1LL << lg;
        d.assign(2 * sz, M::e());
        rep(i, n) d[sz + i] = v[i];
        for (ll i = sz - 1; i >= 1; i--)
            update(i);
    }

    void set(ll p, S x)
    {
        assert(0 <= p && p < n);
        p += sz;
        d[p] = x;
        for (ll i = 1; i <= lg; i++)
            update(p >> i);
    }
    void chop(ll p, S x) { set(p, M::op(get(p), x)); }
    S get(ll p) const
    {
        assert(0 <= p && p < n);
        return d[p + sz];
    }
    S prod(ll l, ll r) const
    {
        assert(0 <= l && l <= r && r <= n);
        S sml = M::e(), smr = M::e();
        l += sz, r += sz;
        while (l < r)
        {
            if (l & 1)
                sml = M::op(sml, d[l++]);
            if (r & 1)
                smr = M::op(d[--r], smr);
            l >>= 1, r >>= 1;
        }
        return M::op(sml, smr);
    }
    S all_prod() const { return d[1]; }

    template <class F>
    ll max_right(ll l, F f) const
    {
        assert(0 <= l && l <= n);
        assert(f(M::e()));
        if (l == n)
            return n;
        l += sz;
        S sm = M::e();
        do
        {
            while (l % 2 == 0)
                l >>= 1;
            if (!f(M::op(sm, d[l])))
            {
                while (l < sz)
                {
                    l = 2 * l;
                    if (f(M::op(sm, d[l])))
                        sm = M::op(sm, d[l++]);
                }
                return l - sz;
            }
            sm = M::op(sm, d[l++]);
        } while ((l & -l) != l);
        return n;
    }
    template <class F>
    ll min_left(ll r, F f) const
    {
        assert(0 <= r && r <= n);
        assert(f(M::e()));
        if (r == 0)
            return 0;
        r += sz;
        S sm = M::e();
        do
        {
            r--;
            while (r > 1 && (r % 2))
                r >>= 1;
            if (!f(M::op(d[r], sm)))
            {
                while (r < sz)
                {
                    r = 2 * r + 1;
                    if (f(M::op(d[r], sm)))
                        sm = M::op(d[r--], sm);
                }
                return r + 1 - sz;
            }
            sm = M::op(d[r], sm);
        } while ((r & -r) != r);
        return 0;
    }
    vector<S> to_vec() const
    {
        vector<S> res(n);
        rep(i, n) res[i] = get(i);
        return res;
    }

private:
    void update(ll k) { d[k] = M::op(d[2 * k], d[2 * k + 1]); }
};

struct M_Sum
{
    using S = ll;
    static S op(S a, S b) { return a + b; }
    static S e() { return 0; }
};
struct M_Min
{
    using S = ll;
    static S op(S a, S b) { return min(a, b); }
    static S e() { return INF; }
};
struct M_Max
{
    using S = ll;
    static S op(S a, S b) { return max(a, b); }
    static S e() { return -INF; }
};
struct M_Xor
{
    using S = ll;
    static S op(S a, S b) { return a ^ b; }
    static S e() { return 0; }
};
struct M_Or
{
    using S = ll;
    static S op(S a, S b) { return a | b; }
    static S e() { return 0; }
};
struct M_And
{
    using S = ll;
    static S op(S a, S b) { return a & b; }
    static S e() { return -1; }
};
struct M_Gcd
{
    using S = ll;
    static S op(S a, S b) { return gcd(a, b); }
    static S e() { return 0; }
};
struct M_MinIdx
{
    using S = pll;
    static S op(S a, S b) { return min(a, b); }
    static S e() { return {INF, INF}; }
};
struct M_MaxIdx
{
    using S = pll;
    static S op(S a, S b) { return max(a, b); }
    static S e() { return {-INF, -INF}; }
};
template <ll MOD>
struct M_Affine
{
    using S = pll;
    static S op(S f, S g)
    {
        return {f.first * g.first % MOD, (f.second * g.first + g.second) % MOD};
    }
    static S e() { return {1, 0}; }
    static ll eval(S f, ll x) { return (f.first * x + f.second) % MOD; }
};
struct M_MaxSubarray
{
    struct S
    {
        ll tot, pre, suf, best;
    };
    static S op(S a, S b)
    {
        if (a.best == -INF)
            return b;
        if (b.best == -INF)
            return a;
        return {a.tot + b.tot, max(a.pre, a.tot + b.pre), max(b.suf, b.tot + a.suf),
                max({a.best, b.best, a.suf + b.pre})};
    }
    static S e() { return {0, -INF, -INF, -INF}; }
};
