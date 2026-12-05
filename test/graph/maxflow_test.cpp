#include "graph/maxflow.h"

mt19937_64 rng(67);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 20000)
    {
        ll n = rnd(2, 7), m = rnd(0, 14), s = rnd(0, n - 1), t = rnd(0, n - 1);
        while (t == s) t = rnd(0, n - 1);
        MaxFlow mf(n);
        vector<array<ll, 3>> es;
        rep(i, m)
        {
            ll a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(0, it % 5 == 0 ? 1000000000000LL : 9);
            if (a == b && it % 3)
                continue;
            ll id = mf.add_edge(a, b, c);
            if (id != (ll)es.size())
                fail("edge id");
            es.push_back({a, b, c});
        }
        ll best = INF;
        rep(mk, 1LL << n)
        {
            if (!(mk >> s & 1) || (mk >> t & 1))
                continue;
            ll c = 0;
            for (auto [a, b, w] : es)
                if ((mk >> a & 1) && !(mk >> b & 1))
                    c += w;
            best = min(best, c);
        }
        ll f = mf.flow(s, t);
        if (f != best)
            fail("flow value");
        vll bal(n, 0);
        rep(i, (ll)es.size())
        {
            ll u = mf.used(i);
            if (u < 0 || u > es[i][2])
                fail("used range");
            bal[es[i][0]] -= u;
            bal[es[i][1]] += u;
        }
        rep(v, n) if (v != s && v != t && bal[v] != 0) fail("conservation");
        if (bal[t] != f || bal[s] != -f)
            fail("flow balance");
        vll side = mf.cut(s);
        if (!side[s] || side[t])
            fail("cut side");
        ll c = 0;
        for (auto [a, b, w] : es)
            if (side[a] && !side[b])
                c += w;
        if (c != f)
            fail("cut value");
    }
    rep(it, 5000)
    {
        ll L = rnd(1, 6), R = rnd(1, 6);
        vvll ok(L, vll(R, 0));
        rep(i, L) rep(j, R) ok[i][j] = rnd(0, 2) == 0;
        ll s = L + R, t = s + 1;
        MaxFlow mf(L + R + 2);
        rep(i, L) mf.add_edge(s, i, 1);
        rep(j, R) mf.add_edge(L + j, t, 1);
        vector<array<ll, 3>> ids;
        rep(i, L) rep(j, R) if (ok[i][j]) ids.push_back({mf.add_edge(i, L + j, 1), i, j});
        ll f = mf.flow(s, t);
        vll dp(1LL << R, -1);
        dp[0] = 0;
        rep(i, L)
        {
            vll nd = dp;
            rep(mk, 1LL << R) if (dp[mk] >= 0) rep(j, R) if (ok[i][j] && !(mk >> j & 1)) nd[mk | 1LL << j] = max(nd[mk | 1LL << j], dp[mk] + 1);
            dp = nd;
        }
        ll best = *max_element(dp.begin(), dp.end());
        if (f != best)
            fail("matching size");
        vll ul(L, 0), ur(R, 0);
        ll c = 0;
        for (auto [id, i, j] : ids)
            if (mf.used(id) == 1)
            {
                if (ul[i]++ || ur[j]++)
                    fail("matching dup");
                c++;
            }
        if (c != f)
            fail("matching edges");
    }
    {
        ll n = 200000;
        MaxFlow mf(n);
        rep(i, n - 1) mf.add_edge(i, i + 1, 5);
        if (mf.flow(0, n - 1) != 5)
            fail("long path");
    }
    cout << "ok MaxFlow" << lf;
    return 0;
}
