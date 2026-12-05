#include "string/trie.h"
mt19937_64 rng(3);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 5000)
    {
        ll n = rnd(1, 10), k = rnd(0, 7);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 7);
#include "pattern/xor_0.inc"
#include "pattern/xor_1.inc"
        ll c = 0;
        rep(l, n) rep(r, l + 1, n + 1)
        {
            ll x = 0;
            rep(i, l, r) x ^= a[i];
            if ((px[r] ^ px[l]) != x)
                fail("xor px");
            if (x == k)
                c++;
        }
        if (ans != c)
            fail("xor count");
        rep(i, n) rep(j, n) if ((a[i] + a[j] != (a[i] ^ a[j]) + 2 * (a[i] & a[j])) || ((a[i] + a[j] == (a[i] ^ a[j])) != ((a[i] & a[j]) == 0))) fail("xor add");
        vll xs(n), ys(n);
        rep(i, n) xs[i] = rnd(-9, 9), ys[i] = rnd(-9, 9);
        ll b1 = 0, mxu = -INF, mnu = INF, mxv = -INF, mnv = INF;
        rep(i, n)
        {
            rep(j, n) b1 = max(b1, abs(xs[i] - xs[j]) + abs(ys[i] - ys[j]));
            mxu = max(mxu, xs[i] + ys[i]), mnu = min(mnu, xs[i] + ys[i]);
            mxv = max(mxv, xs[i] - ys[i]), mnv = min(mnv, xs[i] - ys[i]);
        }
        if (b1 != max(mxu - mnu, mxv - mnv))
            fail("rot45");
        vll sa = a;
        sort(all(sa));
        ll med = sa[n / 2], bm = INF, sm = 0;
        rep(x, -1, 9)
        {
            ll s = 0;
            rep(i, n) s += abs(x - a[i]);
            bm = min(bm, s);
        }
        rep(i, n) sm += abs(med - a[i]);
        if (sm != bm)
            fail("median");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 8);
        vector<string> s(n);
        rep(i, n)
        {
            ll len = rnd(1, 5);
            s[i] = string(len, 'a');
            rep(j, len) s[i][j] = 'a' + rnd(0, 2);
        }
#include "src/string/trie_0.inc"
        rep(i, n)
        {
            string t = s[i];
#include "src/string/trie_1.inc"
            ll best = 0;
            rep(j, n) if (j != i)
            {
                ll l = 0;
                while (l < (ll)min(s[i].size(), s[j].size()) && s[i][l] == s[j][l])
                    l++;
                best = max(best, l);
            }
            if (len != best)
                fail("karuta");
            (void)v;
        }
    }
    cout << "ok snippets i" << lf;
    return 0;
}
