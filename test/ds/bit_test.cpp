#include "ds/bit.h"

mt19937_64 rng(3);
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
        ll n = rnd(0, 40);
        bool neg = it % 2;
        vll a(n, 0);
        BIT bit(n);
        rep(q, 100)
        {
            ll t = n ? rnd(0, 3) : 1;
            if (t == 0)
            {
                ll p = rnd(0, n - 1), x = rnd(neg ? -9 : 0, 9);
                a[p] += x;
                bit.add(p, x);
            }
            if (t == 1)
            {
                ll l = rnd(0, n), r = rnd(l, n), s = 0;
                rep(i, l, r) s += a[i];
                if (bit.prod(l, r) != s)
                    fail("prod");
                s = 0;
                rep(i, r) s += a[i];
                if (bit.pre(r) != s)
                    fail("pre");
            }
            if (t == 2)
            {
                ll p = rnd(0, n - 1);
                if (bit.get(p) != a[p])
                    fail("get");
            }
            if (t == 3 && !neg)
            {
                ll w = rnd(0, 9 * q + 3), p = 0, s = 0;
                while (p < n && s + a[p] < w)
                    s += a[p++];
                if (bit.lower_bound(w) != p)
                    fail("lower_bound");
            }
        }
    }
    cout << "ok BIT" << lf;
    return 0;
}
