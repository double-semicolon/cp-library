#include "base.h"
mt19937_64 rng(21);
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
        ll m = rnd(1, 12), s = rnd(0, m - 1);
        vll to(m);
        rep(i, m) to[i] = rnd(0, m - 1);
        auto nxt = [&](ll x) { return to[x]; };
#include "pattern/cycle_0.inc"
#include "pattern/cycle_1.inc"
        ll cur = s, sm = 0;
        rep(k, 60)
        {
            if (at(k) != cur || total(k) != sm)
                fail("cycle small");
            sm += cur;
            cur = to[cur];
        }
        ll big = rnd(1000, 1000000000000000000LL / 20);
        if (at(big) != at(mu + (big - mu) % lam) || at(big + lam) != at(big))
            fail("cycle big at");
        ll cs = 0;
        rep(i, lam) cs += hist[mu + i];
        if (total(big + lam) - total(big) != cs || total(big + 1) - total(big) != at(big))
            fail("cycle big total");
    }
    rep(it, 5000)
    {
        ll n = rnd(0, 8), W = rnd(0, 15);
        vll w(n), v(n);
        rep(i, n) w[i] = rnd(1, 6), v[i] = rnd(1, 9);
#include "pattern/dp_restore_0.inc"
        ll best = 0;
        rep(mk, 1LL << n)
        {
            ll sw = 0, sv = 0;
            rep(i, n) if (mk >> i & 1) sw += w[i], sv += v[i];
            if (sw <= W)
                best = max(best, sv);
        }
        ll sw = 0, sv = 0;
        rep(i, (ll)pick.size())
        {
            if (i && pick[i - 1] >= pick[i])
                fail("restore order");
            sw += w[pick[i]], sv += v[pick[i]];
        }
        if (dp[n][W] != best || sw > W || sv != best)
            fail("restore knap");
        string a(rnd(0, 7), 'a'), b(rnd(0, 7), 'a');
        for (char &c : a) c = 'a' + rnd(0, 2);
        for (char &c : b) c = 'a' + rnd(0, 2);
        ll la = a.size(), lb = b.size();
        vvll d(la + 1, vll(lb + 1, 0));
        rep(i, la) rep(j2, lb) d[i + 1][j2 + 1] = a[i] == b[j2] ? d[i][j2] + 1 : max(d[i][j2 + 1], d[i + 1][j2]);
        string res;
        ll i = la, j2 = lb;
        while (i > 0 && j2 > 0)
        {
            if (a[i - 1] == b[j2 - 1] && d[i][j2] == d[i - 1][j2 - 1] + 1)
            {
                res += a[i - 1];
                i--, j2--;
            }
            else if (d[i][j2] == d[i - 1][j2])
                i--;
            else
                j2--;
        }
        reverse(all(res));
        auto sub = [&](const string &x, const string &y)
        {
            ll p = 0;
            for (char c : y)
                if (p < (ll)x.size() && x[p] == c)
                    p++;
            return p == (ll)x.size();
        };
        if ((ll)res.size() != d[la][lb] || !sub(res, a) || !sub(res, b))
            fail("restore lcs");
    }
    rep(it, 5000)
    {
        ll n = rnd(1, 8);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 12);
#include "pattern/mex_0.inc"
        rep(i, n) add(a[i]);
        rep(q, 20)
        {
            ll p = rnd(0, n - 1), y = rnd(0, 12);
            del(a[p]);
            add(y);
            a[p] = y;
            ll mx = 0;
            while (find(all(a), mx) != a.end()) mx++;
            if (*out.begin() != mx)
                fail("mex");
        }
    }
    cout << "ok snippets l" << lf;
    return 0;
}
