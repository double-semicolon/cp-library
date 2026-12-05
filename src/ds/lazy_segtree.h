// 遅延セグメント木：区間更新・区間取得
#pragma once
#include "../base.h"

template <class M>
struct LazySegTree
{
    using S = typename M::S;
    using F = typename M::F;
    ll n, sz, lg;
    vector<S> d;
    vector<F> lz;

    LazySegTree() : LazySegTree(0) {}
    explicit LazySegTree(ll n_) : LazySegTree(vector<S>(n_, M::e())) {}
    explicit LazySegTree(const vector<S> &v) : n((ll)v.size())
    {
        lg = 0;
        while ((1LL << lg) < n)
            lg++;
        sz = 1LL << lg;
        d.assign(2 * sz, M::e());
        lz.assign(sz, M::id());
        rep(i, n) d[sz + i] = v[i];
        for (ll i = sz - 1; i >= 1; i--)
            update(i);
    }

    void set(ll p, S x)
    {
        assert(0 <= p && p < n);
        p += sz;
        for (ll i = lg; i >= 1; i--)
            push(p >> i);
        d[p] = x;
        for (ll i = 1; i <= lg; i++)
            update(p >> i);
    }
    S get(ll p)
    {
        assert(0 <= p && p < n);
        p += sz;
        for (ll i = lg; i >= 1; i--)
            push(p >> i);
        return d[p];
    }
    S prod(ll l, ll r)
    {
        assert(0 <= l && l <= r && r <= n);
        if (l == r)
            return M::e();
        l += sz, r += sz;
        for (ll i = lg; i >= 1; i--)
        {
            if (((l >> i) << i) != l)
                push(l >> i);
            if (((r >> i) << i) != r)
                push((r - 1) >> i);
        }
        S sml = M::e(), smr = M::e();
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

    void apply(ll p, F f)
    {
        assert(0 <= p && p < n);
        p += sz;
        for (ll i = lg; i >= 1; i--)
            push(p >> i);
        d[p] = M::mapping(f, d[p]);
        for (ll i = 1; i <= lg; i++)
            update(p >> i);
    }
    void apply(ll l, ll r, F f)
    {
        assert(0 <= l && l <= r && r <= n);
        if (l == r)
            return;
        l += sz, r += sz;
        for (ll i = lg; i >= 1; i--)
        {
            if (((l >> i) << i) != l)
                push(l >> i);
            if (((r >> i) << i) != r)
                push((r - 1) >> i);
        }
        {
            ll l2 = l, r2 = r;
            while (l < r)
            {
                if (l & 1)
                    all_apply(l++, f);
                if (r & 1)
                    all_apply(--r, f);
                l >>= 1, r >>= 1;
            }
            l = l2, r = r2;
        }
        for (ll i = 1; i <= lg; i++)
        {
            if (((l >> i) << i) != l)
                update(l >> i);
            if (((r >> i) << i) != r)
                update((r - 1) >> i);
        }
    }

    template <class G>
    ll max_right(ll l, G g)
    {
        assert(0 <= l && l <= n);
        assert(g(M::e()));
        if (l == n)
            return n;
        l += sz;
        for (ll i = lg; i >= 1; i--)
            push(l >> i);
        S sm = M::e();
        do
        {
            while (l % 2 == 0)
                l >>= 1;
            if (!g(M::op(sm, d[l])))
            {
                while (l < sz)
                {
                    push(l);
                    l = 2 * l;
                    if (g(M::op(sm, d[l])))
                        sm = M::op(sm, d[l++]);
                }
                return l - sz;
            }
            sm = M::op(sm, d[l++]);
        } while ((l & -l) != l);
        return n;
    }
    template <class G>
    ll min_left(ll r, G g)
    {
        assert(0 <= r && r <= n);
        assert(g(M::e()));
        if (r == 0)
            return 0;
        r += sz;
        for (ll i = lg; i >= 1; i--)
            push((r - 1) >> i);
        S sm = M::e();
        do
        {
            r--;
            while (r > 1 && (r % 2))
                r >>= 1;
            if (!g(M::op(d[r], sm)))
            {
                while (r < sz)
                {
                    push(r);
                    r = 2 * r + 1;
                    if (g(M::op(d[r], sm)))
                        sm = M::op(d[r--], sm);
                }
                return r + 1 - sz;
            }
            sm = M::op(d[r], sm);
        } while ((r & -r) != r);
        return 0;
    }
    vector<S> to_vec()
    {
        vector<S> res(n);
        rep(i, n) res[i] = get(i);
        return res;
    }

private:
    void update(ll k) { d[k] = M::op(d[2 * k], d[2 * k + 1]); }
    void all_apply(ll k, F f)
    {
        d[k] = M::mapping(f, d[k]);
        if (k < sz)
            lz[k] = M::composition(f, lz[k]);
    }
    void push(ll k)
    {
        all_apply(2 * k, lz[k]);
        all_apply(2 * k + 1, lz[k]);
        lz[k] = M::id();
    }
};

struct SL
{
    ll s, len;
};

struct L_AddMin
{
    using S = ll;
    using F = ll;
    static S op(S a, S b) { return min(a, b); }
    static S e() { return INF; }
    static S mapping(F f, S x) { return x == INF ? x : x + f; }
    static F composition(F f, F g) { return f + g; }
    static F id() { return 0; }
};
struct L_AddMax
{
    using S = ll;
    using F = ll;
    static S op(S a, S b) { return max(a, b); }
    static S e() { return -INF; }
    static S mapping(F f, S x) { return x == -INF ? x : x + f; }
    static F composition(F f, F g) { return f + g; }
    static F id() { return 0; }
};
struct L_AddSum
{
    using S = SL;
    using F = ll;
    static S op(S a, S b) { return {a.s + b.s, a.len + b.len}; }
    static S e() { return {0, 0}; }
    static S mapping(F f, S x) { return {x.s + f * x.len, x.len}; }
    static F composition(F f, F g) { return f + g; }
    static F id() { return 0; }
};

constexpr ll LAZY_NONE = LLONG_MIN;
struct L_UpdMin
{
    using S = ll;
    using F = ll;
    static S op(S a, S b) { return min(a, b); }
    static S e() { return INF; }
    static S mapping(F f, S x) { return f == LAZY_NONE ? x : f; }
    static F composition(F f, F g) { return f == LAZY_NONE ? g : f; }
    static F id() { return LAZY_NONE; }
};
struct L_UpdMax
{
    using S = ll;
    using F = ll;
    static S op(S a, S b) { return max(a, b); }
    static S e() { return -INF; }
    static S mapping(F f, S x) { return f == LAZY_NONE ? x : f; }
    static F composition(F f, F g) { return f == LAZY_NONE ? g : f; }
    static F id() { return LAZY_NONE; }
};
struct L_UpdSum
{
    using S = SL;
    using F = ll;
    static S op(S a, S b) { return {a.s + b.s, a.len + b.len}; }
    static S e() { return {0, 0}; }
    static S mapping(F f, S x) { return f == LAZY_NONE ? x : S{f * x.len, x.len}; }
    static F composition(F f, F g) { return f == LAZY_NONE ? g : f; }
    static F id() { return LAZY_NONE; }
};
struct L_ChminMin
{
    using S = ll;
    using F = ll;
    static S op(S a, S b) { return min(a, b); }
    static S e() { return INF; }
    static S mapping(F f, S x) { return min(f, x); }
    static F composition(F f, F g) { return min(f, g); }
    static F id() { return INF; }
};
struct L_ChmaxMax
{
    using S = ll;
    using F = ll;
    static S op(S a, S b) { return max(a, b); }
    static S e() { return -INF; }
    static S mapping(F f, S x) { return max(f, x); }
    static F composition(F f, F g) { return max(f, g); }
    static F id() { return -INF; }
};
template <ll MOD>
struct L_AffineSum
{
    using S = SL;
    using F = pll;
    static S op(S a, S b) { return {(a.s + b.s) % MOD, a.len + b.len}; }
    static S e() { return {0, 0}; }
    static S mapping(F f, S x) { return {(f.first * x.s + f.second * x.len) % MOD, x.len}; }
    static F composition(F f, F g)
    {
        return {f.first * g.first % MOD, (f.first * g.second + f.second) % MOD};
    }
    static F id() { return {1, 0}; }
};
struct L_FlipSum
{
    using S = SL;
    using F = bool;
    static S op(S a, S b) { return {a.s + b.s, a.len + b.len}; }
    static S e() { return {0, 0}; }
    static S mapping(F f, S x) { return f ? S{x.len - x.s, x.len} : x; }
    static F composition(F f, F g) { return f ^ g; }
    static F id() { return false; }
};
struct L_AddMinCnt
{
    using S = pll;
    using F = ll;
    static S op(S a, S b)
    {
        if (a.first != b.first)
            return a.first < b.first ? a : b;
        return {a.first, a.second + b.second};
    }
    static S e() { return {INF, 0}; }
    static S mapping(F f, S x) { return x.first == INF ? x : S{x.first + f, x.second}; }
    static F composition(F f, F g) { return f + g; }
    static F id() { return 0; }
};
