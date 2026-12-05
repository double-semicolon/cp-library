#include "base.h"
#include <atcoder/convolution>
#include <atcoder/math>
#include <atcoder/mincostflow>
#include <atcoder/modint>
#include <atcoder/string>
mt19937_64 rng(13);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    {
        ll n = 2, u = 0, v = 1, cap = 3, cost = 5, s = 0, t = 1;
#include "guide/acl_0.inc"
        if (f != 3 || c != 15)
            fail("mcf");
    }
    rep(it, 300)
    {
        ll n = rnd(1, 5);
        vvll w(n, vll(n));
        rep(i, n) rep(j, n) w[i][j] = rnd(0, 20);
#include "guide/acl_1.inc"
        vll p(n);
        iota(p.begin(), p.end(), 0);
        ll best = INF;
        do
        {
            ll c = 0;
            rep(i, n) c += w[i][p[i]];
            best = min(best, c);
        } while (next_permutation(p.begin(), p.end()));
        if (ans != best)
            fail("assign");
    }
    rep(it, 500)
    {
        ll n = rnd(1, 8);
        string s;
        rep(i, n) s += (char)('a' + rnd(0, 1));
#include "guide/acl_2.inc"
        vector<int> b(n);
        iota(b.begin(), b.end(), 0);
        sort(b.begin(), b.end(), [&](int x, int y)
             { return s.substr(x) < s.substr(y); });
        if (sa != b || (ll)lcp.size() != n - 1)
            fail("sa");
        ll tot = n * (n + 1) / 2;
        rep(k, n - 1)
        {
            ll c = 0;
            while (sa[k] + c < n && sa[k + 1] + c < n && s[sa[k] + c] == s[sa[k + 1] + c]) c++;
            if (lcp[k] != c)
                fail("lcp");
            tot -= c;
        }
        set<string> st;
        rep(i, n) rep(len, 1, n - i + 1) st.insert(s.substr(i, len));
        if (tot != (ll)st.size())
            fail("distinct substr");
    }
    rep(it, 500)
    {
        ll n = rnd(0, 20), m = rnd(1, 20), a = rnd(0, 30), b = rnd(0, 30);
#include "guide/acl_3.inc"
        ll w = 0;
        rep(i, n) w += (a * i + b) / m;
        if (s != w)
            fail("floor sum");
    }
    {
        ll n = 3;
        ostringstream out;
#define cout out
#include "guide/acl_4.inc"
#undef cout
        const ll P = 998244353;
        ll p10 = 1;
        rep(i, 10) p10 = p10 * (P - 7) % P;
        if (out.str() != to_string(P - 7) + "\n" || (ll)y.val() != p10 || (ll)(z * x).val() != 1 || (ll)dp.size() != n || dp[0].val() != 0)
            fail("modint");
    }
    rep(it, 300)
    {
        ll n = rnd(1, 6), m = rnd(1, 6);
        vll a(n), b(m);
        rep(i, n) a[i] = rnd(0, 998244352);
        rep(i, m) b[i] = rnd(0, 998244352);
#include "pattern/convolution_0.inc"
        vll w(n + m - 1, 0);
        rep(i, n) rep(j, m) w[i + j] = (w[i + j] + (ll)((__int128)a[i] * b[j] % 998244353)) % 998244353;
        if (c != w)
            fail("convolution");
    }
    cout << "ok acl usage" << lf;
    return 0;
}
