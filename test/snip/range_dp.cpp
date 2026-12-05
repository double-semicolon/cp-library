#include "base.h"
mt19937_64 rng(41);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
const ll P = 998244353;
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(1, 10), k = rnd(-4, 4);
        vll a(n);
        rep(i, n) a[i] = rnd(-3, 3);
#include "pattern/range_dp_2.inc"
        ll br = 0;
        rep(m, 1LL << (n - 1))
        {
            ll cs = 0;
            bool ok = true;
            rep(i, n)
            {
                cs += a[i];
                if (i == n - 1 || (m >> i & 1))
                {
                    if (cs == k) ok = false;
                    cs = 0;
                }
            }
            br += ok;
        }
        if (br != ans)
        {
            cout << "NG avoid " << br << " " << ans << endl;
            return 1;
        }
    }
    cout << "ok snippets range_dp map" << lf;
    return 0;
}
