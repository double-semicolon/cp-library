#include "base.h"
mt19937_64 rng(59);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 2000000)
    {
        ll hi = it % 3 == 0 ? 50 : it % 3 == 1 ? 2000000000LL : (ll)1e18;
        ll a = rnd(1, hi), b = rnd(1, hi), lim = rnd(1, it % 2 ? (ll)4e18 : hi * 3);
        __int128 l = (__int128)(a / gcd(a, b)) * b;
        bool over = a / gcd(a, b) > lim / b;
        if (over != (l > lim))
        {
            cout << "NG lcm" << endl;
            return 1;
        }
        if (!over && lcm(a, b) != (ll)l)
        {
            cout << "NG lcm value" << endl;
            return 1;
        }
    }
    cout << "ok lcm overflow check" << lf;
    return 0;
}
