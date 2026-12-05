#include "base.h"
mt19937_64 rng(101);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 2000000)
    {
        ll a = rnd(-12, 12), b = rnd(1, 12), c = rnd(-12, 12), d = rnd(1, 12);
        bool got = (__int128)a * d < (__int128)c * b;
        ll l = b * d / gcd(b, d);
        bool ex = a * (l / b) < c * (l / d);
        if (got != ex)
        {
            cout << "NG frac" << endl;
            return 1;
        }
    }
    cout << "ok frac compare" << lf;
    return 0;
}
