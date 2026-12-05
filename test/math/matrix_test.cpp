#include "math/matrix.h"
#include "string/zalgo.h"
#include "string/rhash.h"

mt19937_64 rng(18);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 3000)
    {
        ll mod = it % 2 ? 998244353 : rnd(1, 50);
        ll n = rnd(1, 4), k = rnd(1, 4), m = rnd(1, 4);
        vvll a(n, vll(k)), b(k, vll(m));
        rep(i, n) rep(j, k) a[i][j] = rnd(0, mod - 1);
        rep(i, k) rep(j, m) b[i][j] = rnd(0, mod - 1);
        vvll c = mat_mul(a, b, mod);
        rep(i, n) rep(j, m)
        {
            __int128 s = 0;
            rep(l, k) s += (__int128)a[i][l] * b[l][j];
            if (c[i][j] != (ll)(s % mod))
                fail("mat_mul");
        }
        vvll sq(n, vll(n));
        rep(i, n) rep(j, n) sq[i][j] = rnd(0, mod - 1);
        vvll cur(n, vll(n, 0));
        rep(i, n) cur[i][i] = 1 % mod;
        rep(e, 12)
        {
            if (mat_pow(sq, e, mod) != cur)
                fail("mat_pow");
            cur = mat_mul(cur, sq, mod);
        }
        ll x = rnd(0, 1000000000000000000LL), y = rnd(0, 1000000000000000000LL);
        if (mat_pow(sq, x + y, mod) != mat_mul(mat_pow(sq, x, mod), mat_pow(sq, y, mod), mod))
            fail("mat_pow big");
    }
    {
        vvll f = mat_pow({{1, 1}, {1, 0}}, 90, 1000000007);
        if (f[1][0] != 2880067194370816120LL % 1000000007)
            fail("fib");
    }
    rep(it, 5000)
    {
        ll n = rnd(0, 14);
        string s(n, 'a');
        rep(i, n) s[i] = 'a' + rnd(0, it % 3);
        vll z = z_algo(s);
        rep(i, n)
        {
            ll e = 0;
            while (i + e < n && s[e] == s[i + e])
                e++;
            if (z[i] != e)
                fail("z_algo");
        }
        vll v(s.begin(), s.end());
        if (z_algo(v) != z)
            fail("z_algo vector");
        ll m = rnd(0, 14);
        string t(m, 'a');
        rep(i, m) t[i] = 'a' + rnd(0, it % 3);
        RHash hs(s), ht(t);
        rep(l, n + 1) rep(r, l, n + 1)
        {
            rep(l2, n + 1) rep(r2, l2, n + 1) if ((hs.get(l, r) == hs.get(l2, r2)) != (s.substr(l, r - l) == s.substr(l2, r2 - l2))) fail("rhash same");
            rep(l2, m + 1) rep(r2, l2, m + 1) if ((hs.get(l, r) == ht.get(l2, r2)) != (s.substr(l, r - l) == t.substr(l2, r2 - l2))) fail("rhash other");
        }
    }
    cout << "ok matrix z_algo rhash" << lf;
    return 0;
}
