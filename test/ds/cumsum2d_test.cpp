#include "ds/cumsum2d.h"

mt19937_64 rng(4);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 2000)
    {
        ll h = rnd(0, 8), w = rnd(0, 8);
        vvll a(h, vll(w));
        rep(i, h) rep(j, w) a[i][j] = rnd(-9, 9);
        CumSum2D cs(a);
        rep(q, 50)
        {
            ll i1 = rnd(0, h), i2 = rnd(i1, h), j1 = rnd(0, w), j2 = rnd(j1, w), s = 0;
            if (h == 0)
                j1 = j2 = 0;
            rep(i, i1, i2) rep(j, j1, j2) s += a[i][j];
            if (cs.prod(i1, j1, i2, j2) != s)
                fail("prod");
        }
    }
    cout << "ok CumSum2D" << lf;
    return 0;
}
