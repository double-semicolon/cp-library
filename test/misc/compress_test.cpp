#include "misc/compress.h"

mt19937_64 rng(5);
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
        ll n = rnd(0, 30);
        vll a(n);
        rep(i, n) a[i] = rnd(-20, 20) * 1000000000LL;
        Compress cp(a);
        set<ll> st(all(a));
        if (cp.size() != (ll)st.size())
            fail("size");
        rep(i, n)
        {
            ll k = cp.id(a[i]);
            ll less = 0;
            for (ll x : st)
                if (x < a[i])
                    less++;
            if (k != less || cp.val(k) != a[i])
                fail("id / val");
        }
        rep(q, 20)
        {
            ll x = rnd(-22, 22) * 1000000000LL + rnd(-1, 1);
            ll less = 0;
            for (ll y : st)
                if (y < x)
                    less++;
            if (cp.id(x) != less)
                fail("id of missing");
        }
    }
    cout << "ok Compress" << lf;
    return 0;
}
