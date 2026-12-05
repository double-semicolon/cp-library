#include "base.h"
mt19937_64 rng(53);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 30000)
    {
        ll n = rnd(0, 7), M = 14;
        vpll seg(n);
        vll cov(M, 0);
        rep(i, n)
        {
            ll l = rnd(0, M - 1), r = rnd(l + 1, M);
            seg[i] = {l, r};
            rep(x, l, r) cov[x] = 1;
        }
        vll bd(M + 1, 0);
        rep(i, n) bd[seg[i].first] = bd[seg[i].second] = 1;
#include "pattern/interval_union_0.inc"
        vpll ex;
        ll x = 0;
        while (x < M)
        {
            if (!cov[x])
            {
                x++;
                continue;
            }
            ll y = x;
            while (y < M && cov[y]) y++;
            ex.pub({x, y});
            x = y;
        }
        if (mg != ex)
        {
            cout << "NG union" << endl;
            return 1;
        }
    }
    cout << "ok snippets interval_union" << lf;
    return 0;
}
