#include "base.h"
mt19937_64 rng(73);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
#define CHK(c) if (!(c)) { cout << "NG " << #c << endl; return 1; }
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(1, 8), k = rnd(1, n);
        vll a(n);
        for (ll &x : a) x = rnd(0, 63);
        ll br = 0;
        rep(m, 1LL << n) if (popcnt(m) == k)
        {
            ll v = -1;
            rep(i, n) if (m >> i & 1) v = v == -1 ? a[i] : (v & a[i]);
            br = max(br, v);
        }
#include "pattern/bit_greedy_0.inc"
        CHK(ans == br);
    }
    rep(it, 20000)
    {
        ll n = rnd(1, 6), k = rnd(0, 70);
        vll a(n);
        for (ll &x : a) x = rnd(0, 127);
        ll br = -1;
        rep(x, 0, k + 1)
        {
            ll s = 0;
            for (ll y : a) s += x ^ y;
            br = max(br, s);
        }
#include "pattern/bit_greedy_1.inc"
        CHK(ans == br);
    }
    {
        ll n = 100000, k = (1LL << 40) - 1;
        vll a(n, 0);
#include "pattern/bit_greedy_1.inc"
        CHK(ans == n * k);
    }
    cout << "ok snippets bit_greedy" << lf;
    return 0;
}
