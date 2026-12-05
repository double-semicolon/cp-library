#include "graph/twosat.h"

mt19937_64 rng(71);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    ll ng = 0, okc = 0;
    rep(it, 30000)
    {
        ll n = rnd(1, 6), m = rnd(0, 14);
        TwoSat ts(n);
        vector<array<ll, 4>> cs;
        rep(i, m)
        {
            array<ll, 4> c = {rnd(0, n - 1), rnd(0, 1), rnd(0, n - 1), rnd(0, 1)};
            cs.push_back(c);
            ts.add(c[0], c[1], c[2], c[3]);
        }
        bool any = false;
        rep(mk, 1LL << n)
        {
            bool ok = true;
            for (auto &c : cs)
                if ((mk >> c[0] & 1) != c[1] && (mk >> c[2] & 1) != c[3])
                    ok = false;
            if (ok)
                any = true;
        }
        bool r = ts.solve();
        if (r != any)
            fail("twosat exist");
        if (!r)
        {
            ng++;
            continue;
        }
        okc++;
        for (auto &c : cs)
            if (ts.ans[c[0]] != c[1] && ts.ans[c[2]] != c[3])
                fail("twosat assignment");
    }
    if (ng < 2000 || okc < 2000)
        fail("few");
    cout << "ok TwoSat" << lf;
    return 0;
}
