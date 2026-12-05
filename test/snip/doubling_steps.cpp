#include "base.h"
#include "graph/doubling.h"
mt19937_64 rng(97);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 20000)
    {
        ll n = rnd(1, 12);
        vll to(n, -1);
        rep(v, n) if (v + 1 < n && rnd(0, 5) > 0) to[v] = rnd(v + 1, n - 1);
#include "src/graph/doubling_2.inc"
        rep(v, n) rep(t, v + 1, n + 2)
        {
            ll x = v, c = 0;
            while (x != -1 && x < t)
            {
                x = to[x];
                c++;
            }
            ll ex = x == -1 ? -1 : c;
            if (steps(v, t) != ex)
            {
                cout << "NG steps " << v << " " << t << " " << steps(v, t) << " " << ex << endl;
                return 1;
            }
        }
    }
    cout << "ok snippets doubling steps" << lf;
    return 0;
}
