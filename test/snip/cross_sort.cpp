#include "base.h"
mt19937_64 rng(43);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(0, 8), R = it % 2 ? 3 : 1000000000;
        vpll ps;
        rep(i, n)
        {
            ll x = rnd(-R, R), y = rnd(-R, R);
            if (x == 0 && y == 0) continue;
            ps.pub({x, y});
        }
#include "pattern/cross_1.inc"
        auto ang = [&](const pll &p)
        {
            ld t = atan2l((ld)p.second, (ld)p.first);
            if (t < 0) t += 2 * acosl(-1.0L);
            return t;
        };
        rep(i, (ll)ps.size() - 1)
        {
            ld a = ang(ps[i]), b = ang(ps[i + 1]);
            __int128 cr = (__int128)ps[i].first * ps[i + 1].second - (__int128)ps[i].second * ps[i + 1].first;
            __int128 dt = (__int128)ps[i].first * ps[i + 1].first + (__int128)ps[i].second * ps[i + 1].second;
            bool same = cr == 0 && dt > 0;
            if (!same && !(a < b))
            {
                cout << "NG angle" << endl;
                return 1;
            }
        }
    }
    cout << "ok snippets angle sort" << lf;
    return 0;
}
