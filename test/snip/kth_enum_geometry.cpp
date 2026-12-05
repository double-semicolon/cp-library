#include "base.h"
mt19937_64 rng(61);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
#define CHK(c) if (!(c)) { cout << "NG " << #c << endl; return 1; }
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(0, 6), m = rnd(0, 6), k = rnd(0, 40);
        vll a(n), b(m);
        for (ll &x : a) x = rnd(-5, 5);
        for (ll &x : b) x = rnd(-5, 5);
        vll al;
        for (ll x : a) for (ll y : b) al.pub(x + y);
        sort(all(al));
        if ((ll)al.size() > k) al.resize(k);
#include "pattern/kth_enum_0.inc"
        CHK(res == al);
    }
#include "pattern/geometry_basic_0.inc"
    rep(it, 20000)
    {
        ld x = rnd(-9, 9), y = rnd(-9, 9), cx = rnd(-9, 9), cy = rnd(-9, 9);
        ll deg = rnd(0, 360);
        if (x == cx && y == cy) continue;
#include "pattern/geometry_basic_1.inc"
        ld r0 = hypotl(x - cx, y - cy), r1 = hypotl(nx - cx, ny - cy);
        CHK(fabsl(r0 - r1) < 1e-9L);
        ld a0 = atan2l(y - cy, x - cx), a1 = atan2l(ny - cy, nx - cx);
        ld df = (a1 - a0) * 180 / acosl(-1) - deg;
        df = fmodl(fmodl(df, 360) + 360, 360);
        CHK(df < 1e-6L || df > 360 - 1e-6L);
        if (deg == 90) CHK(fabsl(nx - (cx - (y - cy))) < 1e-9L && fabsl(ny - (cy + (x - cx))) < 1e-9L);
    }
    ll tested = 0;
    rep(it, 4000)
    {
        ll x1 = rnd(-6, 6), y1 = rnd(-6, 6), x2 = rnd(-6, 6), y2 = rnd(-6, 6), r1 = rnd(1, 6), r2 = rnd(1, 6);
#include "pattern/geometry_basic_2.inc"
        if (dd == (r1 - r2) * (r1 - r2) || dd == (r1 + r2) * (r1 + r2)) continue;
        ld mn = 1e18, mx = -1e18;
        rep(s, 4000)
        {
            ld th = 2 * acosl(-1) * s / 4000;
            ld px = x1 + r1 * cosl(th), py = y1 + r1 * sinl(th);
            ld f = hypotl(px - x2, py - y2) - r2;
            mn = min(mn, f);
            mx = max(mx, f);
        }
        bool br = mn <= 0 && 0 <= mx;
        CHK(br == hit);
        tested++;
    }
    cout << "ok snippets kth_enum geometry_basic " << tested << lf;
    return 0;
}
