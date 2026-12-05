#include "base.h"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
ll inv(const vll &p)
{
    ll c = 0;
    rep(i, (ll)p.size()) rep(j, i + 1, (ll)p.size()) if (p[i] > p[j]) c++;
    return c;
}
ll cycs(const vll &p)
{
    ll n = p.size(), c = 0;
    vll seen(n, 0);
    rep(s, n) if (!seen[s])
    {
        c++;
        for (ll v = s; !seen[v]; v = p[v]) seen[v] = 1;
    }
    return c;
}
template <class F>
map<vll, ll> run(vll start, F nexts)
{
map<vll, ll> dist;
queue<vll> que;
dist[start] = 0;
que.push(start);
while (!que.empty())
{
    vll s = que.front();
    que.pop();
    for (auto &t : nexts(s))
    {
        if (dist.count(t))
            continue;
        dist[t] = dist[s] + 1;
        que.push(t);
    }
}
    return dist;
}
int main()
{
    ll f[10] = {1, 1, 2, 6, 24, 120, 720, 5040};
    rep(n, 1, 8)
    {
        vll start(n);
        iota(all(start), 0);
        {
#include "guide/arc_0.inc"
            if ((ll)dist.size() != f[n])
                fail("adj size");
            for (auto &[p, d] : dist)
                if (d != inv(p))
                    fail("adj inv");
        }
        if (n > 6)
            continue;
        auto d2 = run(start, [&](const vll &s)
                      {
            vvll res;
            rep(i, n) rep(j, i + 1, n)
            {
                vll t = s;
                swap(t[i], t[j]);
                res.pub(t);
            }
            return res; });
        if ((ll)d2.size() != f[n])
            fail("any size");
        for (auto &[p, d] : d2)
            if (d != n - cycs(p) || d % 2 != inv(p) % 2)
                fail("any swap");
        auto d3 = run(start, [&](const vll &s)
                      {
            vvll res;
            rep(i, n - 2)
            {
                vll t = s;
                swap(t[i], t[i + 2]);
                res.pub(t);
            }
            return res; });
        if ((ll)d3.size() != f[(n + 1) / 2] * f[n / 2])
            fail("skip size");
        for (auto &[p, d] : d3)
            rep(i, n) if (p[i] % 2 != i % 2) fail("skip parity");
        auto d4 = run(start, [&](const vll &s)
                      {
            vvll res;
            rep(i, n - 2)
            {
                vll t = s;
                ll x = t[i];
                t[i] = t[i + 1], t[i + 1] = t[i + 2], t[i + 2] = x;
                res.pub(t);
            }
            return res; });
        if (n >= 3 && (ll)d4.size() != f[n] / 2)
            fail("rot size");
        for (auto &[p, d] : d4)
            if (inv(p) % 2 != 0)
                fail("rot parity");
        vll pw(n);
        rep(i, n) pw[i] = 1LL << i;
        auto d5 = run(pw, [&](const vll &s)
                      {
            vvll res;
            rep(i, (ll)s.size() - 1)
            {
                vll t(s.begin(), s.begin() + i);
                t.pub(s[i] + s[i + 1]);
                t.insert(t.end(), s.begin() + i + 2, s.end());
                res.pub(t);
            }
            return res; });
        if ((ll)d5.size() != (1LL << (n - 1)))
            fail("merge size");
        for (auto &[p, d] : d5)
        {
            ll sm = 0, bit = 0;
            for (ll x : p)
            {
                sm += x;
                ll lo = __builtin_ctzll(x);
                if (lo != bit || ((x >> lo) & ((x >> lo) + 1)) != 0)
                    fail("merge interval");
                bit += __builtin_popcountll(x);
            }
            if (sm != (1LL << n) - 1)
                fail("merge sum");
        }
        mt19937_64 rng(n);
        vll g0(min(n, 4LL));
        ll gg = 0;
        for (ll &x : g0)
        {
            x = (rng() % 6 + 1) * (n % 3 + 1);
            gg = gcd(gg, x);
        }
        auto d6 = run(g0, [&](const vll &s)
                      {
            vvll res;
            rep(i, (ll)s.size()) rep(j, (ll)s.size()) if (i != j && s[i] >= s[j] && s[j] > 0)
            {
                vll t = s;
                t[i] -= t[j];
                res.pub(t);
            }
            return res; });
        for (auto &[p, d] : d6)
        {
            ll h = 0;
            for (ll x : p) h = gcd(h, x);
            if (h != gg)
                fail("gcd invariant");
        }
    }
    rep(n, 1, 3000)
    {
        ll b = 0;
        rep(i, 1, n + 1) b += n / i;
        {
#include "pattern/floor_block_0.inc"
            if (s != b)
                fail("floor");
        }
        for (ll m : {1LL, 2LL, n / 3 + 1, n, n + 5, 2 * n})
        {
            ll bm = 0;
            rep(i, 1, min(n, m) + 1) bm += n / i;
ll s = 0;
for (ll l = 1, r; l <= min(n, m); l = r + 1)
{
    ll q = n / l;
    r = min(n / q, m);
    s += q * (r - l + 1);
}
            if (s != bm)
                fail("floor m");
        }
    }
    {
        ll n = 1000000000000LL;
#include "pattern/floor_block_0.inc"
        cout << s << lf;
    }
    cout << "ok snippets j" << lf;
    return 0;
}
