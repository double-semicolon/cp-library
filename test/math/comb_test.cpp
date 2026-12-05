#include "math/comb.h"

mt19937_64 rng(15);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    for (ll mod : {998244353LL, 1000000007LL, 101LL})
    {
        ll n = mod == 101 ? 100 : 300;
        vvll pas(n + 1, vll(n + 1, 0));
        rep(i, n + 1)
        {
            pas[i][0] = 1;
            rep(j, 1, i + 1) pas[i][j] = (pas[i - 1][j - 1] + pas[i - 1][j]) % mod;
        }
        Comb cb(n, mod);
        rep(i, -2, n + 1) rep(j, -2, n + 3)
        {
            ll c = (i < 0 || j < 0 || j > i) ? 0 : pas[i][j];
            if (cb.C(i, j) != c)
                fail("C");
            ll p = c;
            rep(t, 1, j + 1) p = p * t % mod;
            if (cb.P(i, j) != p)
                fail("P");
        }
        {
            ll big = 300;
            vvll pb(big + 1, vll(big + 1, 0));
            rep(i, big + 1)
            {
                pb[i][0] = 1;
                rep(j, 1, i + 1) pb[i][j] = (pb[i - 1][j - 1] + pb[i - 1][j]) % mod;
            }
            rep(i, -2, big + 1) rep(j, -2, n + 1)
            {
                ll c = (i < 0 || j < 0 || j > i) ? 0 : pb[i][j];
                if (cb.Cbig(i, j) != c)
                    fail("Cbig");
            }
            if (cb.Cbig(1000000000000000000LL, 2) != (1000000000000000000LL % mod) * ((1000000000000000000LL - 1) % mod) % mod * mpow(2, mod - 2, mod) % mod)
                fail("Cbig huge");
        }
        rep(i, 0, n / 2) rep(j, 0, n / 2)
        {
            ll h = j == 0 ? 1 : (i == 0 ? 0 : pas[i + j - 1][j]);
            if (cb.H(i, j) != h)
                fail("H");
        }
    }
    {
        Comb cb(10);
        if (cb.mod != 998244353 || cb.C(10, 3) != 120 || cb.fact[5] != 120)
            fail("default");
    }
    rep(it, 20000)
    {
        ll mod = rnd(1, 1000000007), a = rnd(-1000000000000LL, 1000000000000LL), e = rnd(0, 30);
        ll r = 1 % mod, b = ((a % mod) + mod) % mod;
        rep(i, e) r = r * b % mod;
        if (mpow(a, e, mod) != r)
            fail("mpow");
    }
    if (mpow(2, 1000000000000000000LL, 998244353) != mpow(mpow(2, 1000000000LL, 998244353), 1000000000LL, 998244353))
        fail("mpow big");
    cout << "ok mpow Comb" << lf;
    return 0;
}
