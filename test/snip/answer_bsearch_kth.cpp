#include "base.h"
mt19937_64 rng(89);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 30000)
    {
        ll n = rnd(1, 6), m = rnd(1, 6);
        vll a(n), b(m);
        ll R = it % 2 ? 9 : 1000000000;
        for (ll &x : a) x = rnd(1, R);
        for (ll &x : b) x = rnd(1, R);
        ll k = rnd(1, n * m);
        vll al;
        for (ll x : a) for (ll y : b) al.pub(x * y);
        sort(all(al));
#include "pattern/answer_bsearch_1.inc"
        if (ok != al[k - 1])
        {
            cout << "NG kth product" << endl;
            return 1;
        }
    }
    cout << "ok snippets kth by bsearch" << lf;
    return 0;
}
