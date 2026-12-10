#include "base.h"
#include <atcoder/convolution>
#include "math/comb.h"
const ll P = 998244353;
mt19937_64 rng(77);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 2000)
    {
        ll n = rnd(1, 11), X = rnd(0, 40);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 12);
        auto gen = [&](ll l, ll r)
        {
            vll p = {0}, q;
            rep(i, l, r)
            {
                vll u = p;
                for (ll v : q) u.pub(v);
                q.clear();
                for (ll v : p) q.pub(v + a[i]);
                p = u;
            }
            return pair(p, q);
        };
        auto cnt = [&](vll &x, vll y, vll &z)
        {
            for (ll v : z) y.pub(v);
            sort(all(y));
            ll res = 0;
            for (ll v : x)
            {
                ll w = X - v;
                res += upper_bound(all(y), w) - lower_bound(all(y), w);
            }
            return res;
        };
        ll h = n / 2;
        auto [x0, x1] = gen(0, h);
        auto [y0, y1] = gen(h, n);
        auto [z0, z1] = gen(h + 1, n);
        ll ans = cnt(x0, y0, y1) + cnt(x1, z0, z1);
        ll w = 0;
        rep(b, 1LL << n)
        {
            if (b & (b >> 1))
                continue;
            ll s = 0;
            rep(i, n) if (b >> i & 1) s += a[i];
            w += s == X;
        }
        if (ans != w)
            fail("not adjacent exact");
    }
    rep(it, 500)
    {
        ll m = rnd(1, 9);
        vll x(m), a(m), c(m);
        rep(i, m) x[i] = rnd(0, P - 1), a[i] = rnd(0, P - 1), c[i] = rnd(0, P - 1);
        Comb cb(m);
        {
            vll u(m), g(m);
            rep(i, m) u[m - 1 - i] = x[i] * cb.fact[i] % P, g[i] = cb.ifact[i];
            vll h = atcoder::convolution<998244353>(u, g);
            rep(j, m)
            {
                ll w = 0;
                rep(i, m) w = (w + cb.C(i, j) * x[i]) % P;
                if (h[m - 1 - j] * cb.ifact[j] % P != w)
                    fail("binom per j");
            }
        }
        {
            vll u(m), g(m);
            rep(s, m) u[m - 1 - s] = c[s] * cb.fact[s] % P, g[s] = a[s] * cb.ifact[s] % P;
            vll h = atcoder::convolution<998244353>(u, g);
            rep(k, m)
            {
                ll w = 0;
                rep(i, m - k) w = (w + cb.C(i + k, i) * a[i] % P * c[i + k]) % P;
                if (h[m - 1 - k] * cb.ifact[k] % P != w)
                    fail("binom per k");
            }
        }
    }
    rep(it, 2000)
    {
        ll n = rnd(1, 9), m = rnd(1, 6);
        vll a(n);
        vvll pos(m + 1);
        rep(i, n) a[i] = rnd(1, m), pos[a[i]].pub(i);
        auto no = [&](vll p)
        {
            sort(all(p));
            p.pub(n);
            ll res = 0, pr = -1;
            for (ll x : p)
            {
                ll g = x - pr - 1;
                res += g * (g + 1) / 2;
                pr = x;
            }
            return res;
        };
        ll ans = 0, w = 0;
        rep(c, 1, m + 1)
        {
            vll v = pos[c - 1];
            for (ll x : pos[c]) v.pub(x);
            ans += no(pos[c - 1]) - no(v);
        }
        rep(l, n) rep(r, l + 1, n + 1)
        {
            vll has(m + 2);
            rep(i, l, r) has[a[i]] = 1;
            rep(c, 1, m + 1) w += has[c] && !has[c - 1];
        }
        if (ans != w)
            fail("runs by pos");
    }
    cout << "ok" << endl;
}
