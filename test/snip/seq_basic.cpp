#include "ds/bit.h"
#include "ds/segtree.h"
mt19937_64 rng(11);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 9);
        vll a(n);
        rep(i, n) a[i] = rnd(-5, 5);
        {
            ll l = rnd(0, n), r = rnd(l, n);
#include "pattern/cumsum_0.inc"
            ll b = 0;
            rep(i, l, r) b += a[i];
            if (x != b)
                fail("cumsum");
        }
        {
            ll m = rnd(0, 6);
            vll l(m), r(m), x(m), b(n, 0);
            rep(i, m)
            {
                l[i] = rnd(0, n), r[i] = rnd(l[i], n), x[i] = rnd(-5, 5);
                rep(j, l[i], r[i]) b[j] += x[i];
            }
#include "pattern/imos_0.inc"
            rep(i, n) if (d[i] != b[i]) fail("imos");
        }
        {
            ll c = rnd(1, 5), q = rnd(1, 6);
            rep(i, n) a[i] = rnd(0, c - 1);
            vll l(q), r(q);
            rep(i, q) l[i] = rnd(0, n), r[i] = rnd(l[i], n);
#include "pattern/offline_query_0.inc"
            rep(i, q)
            {
                set<ll> st(a.begin() + l[i], a.begin() + r[i]);
                if (ans[i] != (ll)st.size())
                    fail("offline");
            }
        }
        {
            ll k = rnd(1, 5);
            const ll P = 998244353;
#include "pattern/range_dp_0.inc"
            vll b(n + 1, 0);
            b[0] = 1;
            rep(i, 1, n + 1) rep(j, max(0LL, i - k), i) b[i] += b[j];
            if (dp[n] != b[n] % P)
                fail("range dp sum");
        }
        {
            ll m = rnd(1, 8), k = rnd(0, 3);
            rep(i, n) a[i] = rnd(0, m - 1);
#include "pattern/range_dp_1.inc"
            vll b(n, 1);
            ll best = 0;
            rep(i, n)
            {
                rep(j, i) if (abs(a[i] - a[j]) <= k) b[i] = max(b[i], b[j] + 1);
                best = max(best, b[i]);
            }
            if (ans != best)
                fail("range dp seg");
        }
        {
            string s;
            rep(i, n) s += "()"[rnd(0, 1)];
            vpll v(n);
            rep(i, n) v[i] = s[i] == '(' ? pll{1, 0} : pll{-1, -1};
#include "pattern/seg_monoid_0.inc"
            rep(l, n + 1) rep(r, l, n + 1)
            {
                ll cur = 0, mn = 0;
                rep(i, l, r) cur += s[i] == '(' ? 1 : -1, mn = min(mn, cur);
                pll g = seg.prod(l, r);
                if ((g.first == 0 && g.second >= 0) != (cur == 0 && mn >= 0))
                    fail("seg monoid");
            }
        }
        {
            ll m = rnd(1, 6);
            rep(i, n) a[i] = rnd(0, m - 1);
#include "pattern/value_index_0.inc"
            ll b = 0;
            rep(i, n) rep(j, i + 1, n) if (a[i] > a[j]) b++;
            if (inv != b)
                fail("value index");
        }
    }
    rep(it, 200)
    {
        ld c = rnd(1, 1000000000);
        auto f = [&](ld x)
        { return x * x <= c; };
#include "pattern/answer_bsearch_2.inc"
        if (fabsl(ok - sqrtl(c)) > 1e-9)
            fail("real bsearch");
    }
    cout << "ok seq basic" << lf;
    return 0;
}
