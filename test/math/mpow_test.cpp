#include "math/mpow.h"

mt19937_64 rng(11);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 200000)
    {
        ll mod = it % 2 ? rnd(1, 30) : rnd(1, 1000000007), a = rnd(-50, 50), n = rnd(0, 60);
        if (it % 5 == 0)
            a = rnd(0, 2000000000);
        ll s = 0, p = 1 % mod, am = ((a % mod) + mod) % mod;
        rep(i, n)
        {
            s = (s + p) % mod;
            p = p * am % mod;
        }
        if (geom_sum(a, n, mod) != s)
            fail("geom_sum");
        if (mpow(a, n, mod) != p)
            fail("mpow");
    }
    rep(it, 20000)
    {
        ll mod = rnd(2, 1000000007), a = rnd(0, mod - 1), n = rnd(0, 1000000000000000000LL / 2), k = rnd(0, 1000);
        ll x = geom_sum(a, n + k, mod), y = (geom_sum(a, n, mod) + mpow(a, n, mod) * geom_sum(a, k, mod)) % mod;
        if (x != y)
            fail("geom_sum big");
    }
    cout << "ok mpow geom_sum" << lf;
    return 0;
}
