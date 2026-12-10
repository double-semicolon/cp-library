#include "base.h"
#include <atcoder/convolution>
#include "math/comb.h"
const ll P = 998244353;
mt19937_64 rng(31);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
ll bin(ll n, ll k)
{
    if (k < 0 || k > n)
        return 0;
    vector<vll> c(n + 1, vll(n + 1));
    rep(i, n + 1)
    {
        c[i][0] = 1;
        for (ll j = 1; j <= i; j++) c[i][j] = (c[i - 1][j - 1] + (j < i ? c[i - 1][j] : 0)) % P;
    }
    return c[n][k];
}
int main()
{
    rep(it, 300)
    {
        ll m = rnd(1, 9), na = rnd(0, 7), nb = rnd(0, 7);
        vll A(na), B(nb), x(m), y(m);
        rep(i, na) A[i] = rnd(0, m - 1), x[A[i]]++;
        rep(i, nb) B[i] = rnd(0, m - 1), y[B[i]]++;
        Comb cb(m);
#include "pattern/convolution_1.inc"
        ll w = 0;
        rep(i, na) rep(j, nb) w = (w + bin(A[i], B[j])) % P;
        if (ans != w)
            fail("binom conv");
    }
    rep(it, 300)
    {
        ll n = rnd(1, 7), m = rnd(1, 7);
        vll a(n), b(m);
        rep(i, n) a[i] = rnd(0, P - 1);
        rep(i, m) b[i] = rnd(0, P - 1);
        Comb cb(n + m);
        vll f(n), g(m);
        rep(i, n) f[i] = a[i] * cb.ifact[i] % P;
        rep(k, m) g[k] = b[k] * cb.ifact[k] % P;
        vll h = atcoder::convolution<998244353>(f, g);
        vll w(n + m - 1);
        rep(i, n) rep(k, m) w[i + k] = (w[i + k] + bin(i + k, i) * a[i] % P * b[k]) % P;
        rep(s, n + m - 1) if (h[s] * cb.fact[s] % P != w[s]) fail("binom conv2");
    }
    rep(it, 200)
    {
        ll N = rnd(0, 7);
        vll md = {rnd(1, 4), rnd(1, 4), rnd(1, 4)};
        Comb cb(N + 1);
        vll h1 = {1}, h2 = {1};
        rep(t, 3)
        {
            vll u(N + 1), v(N + 1);
            rep(k, N + 1) if (k % md[t] == 0) u[k] = 1, v[k] = cb.ifact[k];
            h1 = atcoder::convolution<998244353>(h1, u), h1.resize(N + 1);
            h2 = atcoder::convolution<998244353>(h2, v), h2.resize(N + 1);
        }
        ll w1 = 0, w2 = 0, pw = 1;
        rep(i, N) pw *= 3;
        rep(p, N + 1) rep(q, N + 1 - p) w1 += p % md[0] == 0 && q % md[1] == 0 && (N - p - q) % md[2] == 0;
        rep(c, pw)
        {
            vll k(3);
            ll t = c;
            rep(i, N) k[t % 3]++, t /= 3;
            w2 += k[0] % md[0] == 0 && k[1] % md[1] == 0 && k[2] % md[2] == 0;
        }
        if (h1[N] != w1 % P || h2[N] * cb.fact[N] % P != w2 % P)
            fail("boxes");
    }
    rep(it, 500)
    {
        ll n = rnd(1, 7), K = rnd(0, 5);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 1) ? rnd(0, 5) : rnd(0, 2000000000);
        Comb cb(K);
        ll w = 0, w2 = 0;
        rep(l, n) for (ll r = l + 1; r <= n; r++)
        {
            ll s = 0, t = 1;
            for (ll i = l; i < r; i++) s = (s + a[i]) % P;
            rep(j, K) t = t * s % P;
            w = (w + t) % P;
        }
        rep(b, 1LL << n)
        {
            ll s = 0, t = 1;
            rep(i, n) if (b >> i & 1) s = (s + a[i]) % P;
            rep(j, K) t = t * s % P;
            w2 = (w2 + t) % P;
        }
        {
#include "pattern/contribution_2.inc"
            if (ans != w)
                fail("range power");
        }
        {
            vll d(K + 1);
            d[0] = 1;
            rep(i, n)
            {
                vll pw(K + 1, 1), e(K + 1);
                rep(j, K) pw[j + 1] = pw[j] * (a[i] % P) % P;
                rep(k, K + 1) rep(j, k + 1) e[k] = (e[k] + cb.C(k, j) * d[j] % P * pw[k - j]) % P;
                rep(k, K + 1) d[k] = (d[k] + e[k]) % P;
            }
            if (d[K] != w2)
                fail("subset power");
        }
    }
    rep(it, 2000)
    {
        ll n = rnd(1, 8), m = rnd(1, 6);
        vll a(n);
        rep(i, n) a[i] = rnd(1, m);
        auto no = [&](ll c1, ll c2)
        {
            ll g = 0, res = 0;
            rep(i, n + 1)
            {
                if (i == n || a[i] == c1 || a[i] == c2)
                    res += g * (g + 1) / 2, g = 0;
                else
                    g++;
            }
            return res;
        };
        ll w = 0, e = 0;
        rep(l, n) for (ll r = l + 1; r <= n; r++)
        {
            vll has(m + 2);
            for (ll i = l; i < r; i++) has[a[i]] = 1;
            for (ll c = 1; c <= m; c++) w += has[c] && !has[c - 1];
        }
        for (ll c = 1; c <= m; c++)
        {
            ll bw = 0;
            rep(l, n) for (ll r = l + 1; r <= n; r++)
            {
                bool ok = true;
                for (ll i = l; i < r; i++) ok = ok && a[i] != c;
                bw += ok;
            }
            if (bw != no(c, c))
                fail("gap");
            e += no(c - 1, c - 1) - no(c - 1, c);
        }
        if (w != e)
            fail("runs");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 5), Y = rnd(1, 150), M = rnd(0, n);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 5) ? rnd(1, 12) : rnd(1, 4000000000000000000LL);
        if (rnd(0, 9) == 0)
            Y = rnd(1, 1000000000000000000LL);
#include "pattern/inclusion_exclusion_1.inc"
        if (Y <= 150)
        {
            ll w = 0;
            for (ll v = 1; v <= Y; v++)
            {
                ll c = 0;
                rep(i, n) c += v % a[i] == 0;
                w += c == M;
            }
            if (ans != w)
                fail("exact M");
        }
        ll tot = 0;
        rep(s, 1LL << n)
        {
            if (f[s] < 0)
                fail("exact M neg");
            tot += f[s];
        }
        if (tot != Y)
            fail("exact M total");
    }
    rep(it, 300)
    {
        ll n = rnd(0, 6), m = rnd(1, 4), M = rnd(0, m);
        Comb cb(m);
        ll e = 0;
        for (ll k = M; k <= m; k++)
        {
            ll t = cb.C(k, M) * cb.C(m, k) % P * mpow(m - k, n, P) % P;
            e = (e + ((k - M) % 2 ? P - t : t)) % P;
        }
        ll pw = 1, w = 0;
        rep(i, n) pw *= m;
        rep(c, pw)
        {
            ll t = c, b = 0;
            rep(i, n) b |= 1LL << (t % m), t /= m;
            w += m - __builtin_popcountll(b) == M;
        }
        if (e != w % P)
            fail("exact M sym");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 11), M = rnd(1, 7);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 20);
#include "pattern/half_enum_1.inc"
        ll w = 0;
        rep(b, 1LL << n)
        {
            if (b & (b >> 1))
                continue;
            ll s = 0;
            rep(i, n) if (b >> i & 1) s += a[i];
            w += s % M == 0;
        }
        if (ans != w)
            fail("not adjacent");
    }
    {
        ll n = 30, c = 0;
        auto dfs = [&](auto &&f, ll i) -> void
        {
            if (i >= n)
            {
                c++;
                return;
            }
            f(f, i + 1);
            f(f, i + 2);
        };
        dfs(dfs, 0);
        if (c != 2178309)
            fail("fib");
    }
    rep(it, 1500)
    {
        ll n = rnd(1, 7), D = rnd(0, 3);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 6);
        sort(all(a));
        Comb cb(n);
        ll e = 1, l = 0;
        for (ll i = 0, j; i < n; i = j)
        {
            j = i;
            while (j < n && a[j] == a[i]) j++;
            while (a[l] < a[i] - D) l++;
            ll k = i - l, c = j - i;
            if (cb.H(k + 1, c) != cb.C(k + c, c))
                fail("H");
            e = e * cb.C(k + c, c) % P;
        }
        ll w = 0;
        vll b = a;
        do
        {
            bool ok = true;
            rep(i, n - 1) ok = ok && b[i] - D <= b[i + 1];
            w += ok;
        } while (next_permutation(all(b)));
        if (e != w)
            fail("insert dp");
    }
    rep(it, 3000)
    {
        ll B = rnd(1, 6), n = rnd(1, 7), M = rnd(0, 1LL << B);
        vll a(n);
        rep(i, n) a[i] = rnd(0, (1LL << B) - 1);
        if (rnd(0, 3) == 0)
            rep(i, n) a[i] &= rnd(0, (1LL << B) - 1);
#include "pattern/xor_2.inc"
#include "pattern/xor_3.inc"
        ll W = (1LL << B) - 1, w = 0;
        rep(x, 1LL << B)
        {
            ll lo = INF, hi = -1;
            rep(i, n) chmin(lo, x ^ a[i]), chmax(hi, x ^ a[i]);
            if (mn(x) != lo || W - mn(x ^ W) != hi)
                fail("xor min");
            if (x < M)
                w += lo;
        }
        if (ans != w)
            fail("xor min total");
    }
    {
        ll B = 31, n = 3, M = 1LL << 31;
        vll a = {0, 0, 0};
#include "pattern/xor_2.inc"
#include "pattern/xor_3.inc"
        if (mn(5) != 5 || ans != M / 2 * (M - 1))
            fail("xor min big");
    }
    rep(it, 500)
    {
        ll gn = rnd(1, 3), n = 0;
        vll ws, h = {1};
        Comb cb(10);
        rep(t, gn)
        {
            ll w = rnd(0, P - 1), c = rnd(1, 3);
            vll u(c + 1);
            rep(i, c + 1) u[i] = cb.C(c, i) * mpow(w, i, P) % P;
            h = atcoder::convolution<998244353>(h, u);
            rep(i, c) ws.pub(w);
            n += c;
        }
        auto el = [&](ll skip)
        {
            vll e(n + 1);
            rep(b, 1LL << n)
            {
                if (skip >= 0 && (b >> skip & 1))
                    continue;
                ll t = 1;
                rep(i, n) if (b >> i & 1) t = t * ws[i] % P;
                e[__builtin_popcountll(b)] = (e[__builtin_popcountll(b)] + t) % P;
            }
            return e;
        };
        if (h != el(-1))
            fail("poly");
        ll z = rnd(0, n - 1), w = ws[z];
        vll g(n + 1);
        g[0] = h[0];
        rep(i, 1, n + 1) g[i] = ((h[i] - w * g[i - 1]) % P + P) % P;
        if (g != el(z))
            fail("poly div");
    }
    cout << "ok fix_count" << lf;
    return 0;
}
