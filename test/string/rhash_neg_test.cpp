#include "string/rhash.h"
mt19937_64 rng(5);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 8), ty = it % 3;
        vll v(n);
        rep(i, n) v[i] = ty == 0 ? rnd(-2, 2) : ty == 1 ? rnd(-1000000000000000000LL, 1000000000000000000LL) : rnd(-2, 1) * 1000000000000000000LL;
        RHash rh(v);
        rep(a, n) rep(b, a, n + 1) rep(c, n) rep(d, c, n + 1)
        {
            bool same = vll(v.begin() + a, v.begin() + b) == vll(v.begin() + c, v.begin() + d);
            if (same != (rh.get(a, b) == rh.get(c, d)))
            {
                cout << "NG rhash neg" << endl;
                return 1;
            }
        }
        string s;
        rep(i, n) s += (char)rnd(-128, 127);
        RHash rs(s);
        rep(a, n) rep(b, a, n + 1) rep(c, n) rep(d, c, n + 1)
        {
            bool same = s.substr(a, b - a) == s.substr(c, d - c);
            if (same != (rs.get(a, b) == rs.get(c, d)))
            {
                cout << "NG rhash char" << endl;
                return 1;
            }
        }
    }
    cout << "ok rhash neg" << lf;
    return 0;
}
