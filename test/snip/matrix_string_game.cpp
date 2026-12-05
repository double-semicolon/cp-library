#include "math/matrix.h"
#include "math/comb.h"
#include "string/zalgo.h"
#include "string/rhash.h"
mt19937_64 rng(25);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cerr << "NG " << s << endl;
    exit(1);
}
const ll P = 998244353;
int main()
{
    rep(it, 3000)
    {
        {
            ll k = rnd(0, 80);
            vll fb(k + 3, 0);
            fb[1] = 1;
            rep(i, 2, k + 3) fb[i] = (fb[i - 1] + fb[i - 2]) % P;
#include "src/math/matrix_0.inc"
#include "src/math/matrix_1.inc"
            if (p[1][0] != fb[k] || res[0][0] != fb[k + 1] || res[1][0] != fb[k])
                fail("matrix");
        }
        {
            ll n = rnd(0, 12), tm = rnd(1, 3);
            string s(n, 'a'), t(tm, 'a');
            rep(i, n) s[i] = 'a' + rnd(0, 1);
            rep(i, tm) t[i] = 'a' + rnd(0, 1);
            {
#include "src/string/zalgo_0.inc"
                if ((ll)z.size() != n)
                    fail("z0");
            }
            {
#include "src/string/zalgo_1.inc"
                vll e;
                rep(i, n) if (i + tm <= n && s.substr(i, tm) == t) e.pub(i);
                if (pos != e)
                    fail("z search");
            }
            if (n >= 1)
            {
                ll l = rnd(0, n), r = rnd(l, n), l2 = rnd(0, n), r2 = rnd(l2, n);
#include "src/string/rhash_0.inc"
#include "src/string/rhash_1.inc"
                if (f != (s.substr(l, r - l) == s.substr(l2, r2 - l2)))
                    fail("rhash");
                string rs(s.rbegin(), s.rend());
                RHash rr(rs);
                string sub = s.substr(l, r - l), rev(sub.rbegin(), sub.rend());
                if ((rh.get(l, r) == rr.get(n - r, n - l)) != (sub == rev))
                    fail("rhash palindrome");
            }
        }
        {
            ll m = rnd(1, 4), n = rnd(0, 6), e = 0, tot = 1;
            rep(i, n) tot *= m;
            rep(c, tot)
            {
                ll x = c, seen = 0;
                rep(i, n) seen |= 1LL << (x % m), x /= m;
                e += seen == (1LL << m) - 1;
            }
#include "pattern/inclusion_exclusion_0.inc"
            if (ans != e % P)
                fail("inclusion-exclusion");
        }
        {
            ll k = rnd(0, 25), na = rnd(1, 3);
            vll a(na);
            rep(i, na) a[i] = rnd(1, 5);
            vll memo(k + 1, -1);
            auto w = [&](auto &&f, ll i) -> ll
            {
                if (memo[i] != -1)
                    return memo[i];
                ll r = 0;
                for (ll x : a)
                    if (i >= x && !f(f, i - x))
                        r = 1;
                return memo[i] = r;
            };
            {
#include "pattern/game_0.inc"
                rep(i, k + 1) if (win[i] != w(w, i)) fail("game win");
            }
            ll m = rnd(1, 7);
            vll p = {rnd(0, m), rnd(0, m), m};
            map<vll, ll> mm;
            auto w3 = [&](auto &&f, vll st) -> ll
            {
                if (mm.count(st))
                    return mm[st];
                ll r = 0;
                rep(j, 3) for (ll x : a) if (st[j] >= x)
                {
                    vll nx = st;
                    nx[j] -= x;
                    if (!f(f, nx))
                        r = 1;
                }
                return mm[st] = r;
            };
            {
#include "pattern/game_1.inc"
                if ((x != 0) != (w3(w3, p) == 1))
                    fail("game grundy");
            }
        }
    }
    cout << "ok snippets3" << lf;
}
