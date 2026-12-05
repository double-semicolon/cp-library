#include "base.h"
mt19937_64 rng(8);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
string hidden;
ll qcnt, pending, answer;
struct FOut
{
    ostringstream buf;
    template <class T>
    FOut &operator<<(const T &x)
    {
        buf << x;
        return *this;
    }
    FOut &operator<<(ostream &(*)(ostream &))
    {
        string s = buf.str();
        buf.str("");
        ll v = stoll(s.substr(2));
        if (s[0] == '?')
        {
            qcnt++;
            if (v < 1 || v > (ll)hidden.size())
                fail("bad query");
            pending = hidden[v - 1] - '0';
        }
        else
            answer = v;
        return *this;
    }
} fout;
struct FIn
{
    FIn &operator>>(ll &r)
    {
        r = pending;
        return *this;
    }
} fin;
void t_inter()
{
    rep(it, 5000)
    {
        ll n = rnd(2, 40);
        hidden = string(n, '0');
        rep(i, n) hidden[i] = '0' + rnd(0, 1);
        hidden[0] = '0', hidden[n - 1] = '1';
        qcnt = 0, answer = -1;
#define cout fout
#define cin fin
#include "pattern/interactive_0.inc"
#undef cout
#undef cin
        if (answer < 1 || answer >= n || hidden[answer - 1] != '0' || hidden[answer] != '1')
            fail("interactive answer");
        ll lim = 0;
        while ((1LL << lim) < n) lim++;
        if (qcnt > lim)
            fail("interactive count");
    }
}
int main()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 7);
        vll good(1LL << n, 0);
        rep(t, 1, 1LL << n) good[t] = (__builtin_popcountll(t) == 1 || rnd(0, 2) == 0);
        ll best = INF;
        auto go = [&](auto &&go, ll rest, ll c) -> void
        {
            if (rest == 0)
            {
                best = min(best, c);
                return;
            }
            ll lowb = rest & -rest;
            for (ll t = rest; t > 0; t = (t - 1) & rest)
                if ((t & lowb) && good[t])
                    go(go, rest ^ t, c + 1);
        };
        go(go, (1LL << n) - 1, 0);
        {
#include "pattern/bit_dp_2.inc"
            if (ans != best)
                fail("group");
        }
        vll subs;
        ll s0 = rnd(0, (1LL << n) - 1);
        for (ll t = s0; t > 0; t = (t - 1) & s0) subs.pub(t);
        ll cnt = 0;
        rep(t, 1, 1LL << n) if ((t & s0) == t) cnt++;
        sort(all(subs));
        if ((ll)subs.size() != cnt || unique(all(subs)) != subs.end())
            fail("submask");
    }
    vll f0(3001, 0), g0(3001, 0);
    f0[0] = 1;
    rep(x, 1, 3001) f0[x] = f0[x / 2] + f0[x / 3];
    rep(x, 2, 3001) g0[x] = x + g0[x / 2] + g0[(x + 1) / 2];
    rep(n, 0, 3001)
    {
#include "pattern/memo_0.inc"
        if (ans != f0[n])
            fail("memo");
        if (n >= 1)
        {
            map<ll, ll> mm;
            auto h = [&](auto &&h, ll x) -> ll
            {
                if (x == 1)
                    return 0;
                if (mm.count(x))
                    return mm[x];
                return mm[x] = x + h(h, x / 2) + h(h, (x + 1) / 2);
            };
            if (h(h, n) != g0[n])
                fail("memo divide");
        }
    }
    {
        ll n = 1000000000000000000LL;
#include "pattern/memo_0.inc"
        cout << ans << " " << memo.size() << lf;
    }
    t_inter();
#include "pattern/cross_0.inc"
    rep(it, 200000)
    {
        pll a = {rnd(-6, 6), rnd(-6, 6)}, b = {rnd(-6, 6), rnd(-6, 6)}, c = {rnd(-6, 6), rnd(-6, 6)};
        ll cr = cross(a, b, c);
        ll dx1 = b.first - a.first, dy1 = b.second - a.second, dx2 = c.first - a.first, dy2 = c.second - a.second;
        bool col = false;
        if ((dx1 == 0 && dy1 == 0) || (dx2 == 0 && dy2 == 0))
            col = true;
        else
        {
            ll g1 = gcd(abs(dx1), abs(dy1)), g2 = gcd(abs(dx2), abs(dy2));
            pll u = {dx1 / g1, dy1 / g1}, v = {dx2 / g2, dy2 / g2};
            col = (u == v) || (u == pll{-v.first, -v.second});
        }
        if ((cr == 0) != col)
            fail("cross collinear");
        if (!col)
        {
            long double ang = atan2l((long double)dy2, (long double)dx2) - atan2l((long double)dy1, (long double)dx1);
            const long double PI = acosl(-1.0L);
            while (ang <= -PI) ang += 2 * PI;
            while (ang > PI) ang -= 2 * PI;
            if ((cr > 0) != (ang > 0))
                fail("cross side");
        }
        ll twice = abs(a.first * (b.second - c.second) + b.first * (c.second - a.second) + c.first * (a.second - b.second));
        if (abs(cr) != twice)
            fail("cross area");
    }
    cout << "ok snippets k" << lf;
    return 0;
}
