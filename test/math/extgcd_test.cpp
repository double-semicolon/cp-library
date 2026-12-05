#include "math/extgcd.h"

mt19937_64 rng(31);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(a, -40, 41) rep(b, -40, 41)
    {
        auto [g, x, y] = ext_gcd(a, b);
        if (g != gcd(abs(a), abs(b)) || a * x + b * y != g)
            fail("ext_gcd small");
    }
    rep(it, 200000)
    {
        ll a = rnd(-1000000000000000000LL, 1000000000000000000LL), b = rnd(-1000000000000000000LL, 1000000000000000000LL);
        if (it % 3 == 0)
            b = rnd(-1000, 1000);
        auto [g, x, y] = ext_gcd(a, b);
        if (g != gcd(a < 0 ? -a : a, b < 0 ? -b : b) || (__int128)a * x + (__int128)b * y != g)
            fail("ext_gcd big");
    }
    rep(m, 1, 60) rep(a, -70, 71)
    {
        ll best = -1;
        rep(x, m) if ((((a * x - 1) % m) + m) % m == 0)
        {
            best = x;
            break;
        }
        if (inv_mod(a, m) != best)
            fail("inv_mod");
        rep(b, -70, 71)
        {
            ll bx = -1;
            rep(x, m) if ((((a * x - b) % m) + m) % m == 0)
            {
                bx = x;
                break;
            }
            if (lin_cong(a, b, m) != bx)
                fail("lin_cong");
        }
    }
    rep(it, 200000)
    {
        ll m = rnd(1, 1000000000000000000LL), a = rnd(-m, m), x0 = rnd(0, m - 1);
        ll b = (ll)((__int128)a * x0 % m);
        ll x = lin_cong(a, b, m);
        if (x < 0 || x > x0 || x >= m || (ll)((((__int128)a * x - b) % m + m) % m) != 0)
            fail("lin_cong big");
        ll iv = inv_mod(a, m);
        if (gcd(a < 0 ? -a : a, m) == 1)
        {
            if (iv < 0 || iv >= m || (ll)((((__int128)a * iv - 1) % m + m) % m) != 0)
                fail("inv_mod big");
        }
        else if (iv != -1)
            fail("inv_mod big none");
    }
    rep(m1, 1, 25) rep(m2, 1, 25) rep(r1, -3, m1 + 3) rep(r2, -3, m2 + 3)
    {
        ll l = m1 / gcd(m1, m2) * m2, best = -1;
        rep(x, l) if ((x - r1) % m1 == 0 && (x - r2) % m2 == 0)
        {
            best = x;
            break;
        }
        pll c = crt(r1, m1, r2, m2);
        if (best == -1 ? c != pll{-1, -1} : c != pll{best, l})
            fail("crt small");
    }
    ll none = 0;
    rep(it, 200000)
    {
        ll m1 = rnd(1, 2000000000), m2 = rnd(1, 2000000000);
        if (it % 2)
        {
            ll g = rnd(1, 1000);
            m1 = g * rnd(1, 1000000), m2 = g * rnd(1, 1000000);
        }
        ll r1 = rnd(0, m1 - 1), r2 = rnd(0, m2 - 1);
        if (it % 4 == 1)
        {
            ll x0 = rnd(0, 1000000000000000000LL);
            r1 = x0 % m1, r2 = x0 % m2;
        }
        auto [x, l] = crt(r1, m1, r2, m2);
        ll g = gcd(m1, m2);
        if ((r2 - r1) % g != 0)
        {
            none++;
            if (x != -1 || l != -1)
                fail("crt big none");
            continue;
        }
        if (l != m1 / g * m2 || x < 0 || x >= l || x % m1 != r1 || x % m2 != r2)
            fail("crt big");
    }
    if (none < 1000)
        fail("crt few none");
    cout << "ok ext_gcd inv_mod lin_cong crt" << lf;
    return 0;
}
