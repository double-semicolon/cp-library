#include "math/divs.h"
mt19937_64 rng(91);
ll rnd(ll l, ll r) { return l + (ll)(rng() % (ull)(r - l + 1)); }
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
void t_pairs()
{
    rep(it, 3000)
    {
        ll n = rnd(2, 8);
        vll a(n);
        rep(i, n) a[i] = rnd(-6, 6);
        sort(a.begin(), a.end());
        vll pr;
        rep(i, n) rep(j, i + 1, n) pr.pub(a[i] * a[j]);
        sort(pr.begin(), pr.end());
        ll k = rnd(1, pr.size());
#include "pattern/answer_bsearch_2.inc"
        ll ok = 1000000000000000000, ng = -1000000000000000001;
        while (abs(ok - ng) > 1)
        {
            ll mid = (ok + ng) / 2;
            (f(mid) ? ok : ng) = mid;
        }
        if (ok != pr[k - 1])
            fail("pairs kth");
    }
}
void t_three()
{
    rep(it, 300)
    {
        ll n = rnd(1, 7);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 20);
#include "pattern/bit_search_1.inc"
        ll best = INF, cntall = 0;
        auto go = [&](auto &&self, ll i, ll x, ll y, ll z) -> void
        {
            if (i == n)
            {
                cntall++;
                best = min(best, max({x, y, z}));
                return;
            }
            self(self, i + 1, x + a[i], y, z);
            self(self, i + 1, x, y + a[i], z);
            self(self, i + 1, x, y, z + a[i]);
        };
        go(go, 0, 0, 0, 0);
        if (ans != best || tot != cntall)
            fail("three way");
    }
}
void t_reach()
{
    rep(it, 2000)
    {
        ll n = rnd(1, 8);
        const ll MX = 16;
        vector<bitset<MX>> b(n);
        vvll r(n, vll(n, 0));
        rep(i, n) rep(j, n) if (rnd(0, 4) == 0) b[i][j] = 1, r[i][j] = 1;
        rep(k, n) rep(i, n) rep(j, n) if (r[i][k] && r[k][j]) r[i][j] = 1;
#include "pattern/bitset_2.inc"
        rep(i, n) rep(j, n) if ((ll)b[i][j] != r[i][j]) fail("reach");
    }
}
void t_cumsum()
{
    rep(it, 5000)
    {
        ll n = rnd(0, 9), k = rnd(-6, 6), M = rnd(1, 5);
        vll a(n);
        rep(i, n) a[i] = rnd(-5, 5);
        ll l = 0, r = n;
#include "pattern/cumsum_0.inc"
        if (x != s[n])
            fail("cumsum");
        {
#include "pattern/cumsum_1.inc"
            ll b = 0;
            rep(L, n) rep(R, L + 1, n + 1) if (s[R] - s[L] == k) b++;
            if (ans != b)
                fail("sum k");
        }
        {
            map<ll, ll> cnt;
            ll ans = 0;
            rep(q, n + 1)
            {
                ll m = ((s[q] % M) + M) % M;
                ans += cnt[m];
                cnt[m]++;
            }
            ll b = 0;
            rep(L, n) rep(R, L + 1, n + 1) if ((s[R] - s[L]) % M == 0) b++;
            if (ans != b)
                fail("sum mult");
        }
    }
}
void t_digit()
{
    const ll P = 998244353;
    auto good = [&](ll v)
    {
        string t = to_string(v);
        rep(i, 1, t.size()) if (t[i] == t[i - 1]) return false;
        return true;
    };
    vll pre(30001, 0);
    rep(v, 1, 30001) pre[v] = pre[v - 1] + good(v);
    rep(N, 0, 30001)
    {
        if (N > 3000 && N % 7)
            continue;
        string s = to_string(N);
        if (N % 3 == 0)
            s = "00" + s;
#include "pattern/digit_dp_1.inc"
        if (ans != pre[N])
            fail("digit neighbor");
    }
    rep(N, 0, 3000)
    {
        ll D = N % 7 + 1;
        string s = to_string(N);
#include "pattern/digit_dp_0.inc"
        ll le = 0, lt = 0;
        rep(v, 0, N + 1)
        {
            ll sm = 0;
            for (char ch : to_string(v)) sm += ch - '0';
            if (sm % D == 0)
            {
                le++;
                if (v < N)
                    lt++;
            }
        }
        if (ans != le || dp[1][0] != lt)
            fail("digit less than");
    }
}
void t_game()
{
    rep(it, 3000)
    {
        ll k = rnd(0, 25), m = rnd(1, 4);
        set<ll> as;
        rep(i, m) as.insert(rnd(1, 6));
        if (it % 2)
            as.insert(1);
        vll a(as.begin(), as.end());
#include "pattern/game_2.inc"
        map<ll, pll> memo;
        auto go = [&](auto &&self, ll i) -> pll
        {
            if (memo.count(i))
                return memo[i];
            pll best = {0, 0};
            ll bd = -INF;
            for (ll x : a)
                if (i >= x)
                {
                    auto [p, q] = self(self, i - x);
                    if (x + q - p > bd)
                        bd = x + q - p, best = {x + q, p};
                }
            return memo[i] = best;
        };
        rep(i, k + 1)
        {
            auto [p, q] = go(go, i);
            if (dp[i] != p - q)
                fail("score diff");
            if (as.count(1) && (p + q != i || p != (i + dp[i]) / 2))
                fail("score total");
        }
    }
    {
        ll m = 40;
        vll a, p = {3, 5, 6};
        rep(x, 1, m + 1) a.pub(x);
#include "pattern/game_1.inc"
        rep(i, m + 1) if (gr[i] != i) fail("nim");
        if (x != (3 ^ 5 ^ 6))
            fail("nim xor");
    }
}
void t_claims()
{
    rep(it, 3000)
    {
        ll n = rnd(1, 7), M = rnd(1, 6);
        vll a(n);
        rep(i, n) a[i] = rnd(1, 9);
#include "pattern/circular_0.inc"
        ll b = 0;
        rep(i, n) rep(len, 1, n) if (arc(i, len) % M == 0) b++;
        vll cnt(M, 0);
        ll ans = 0;
        rep(j, 1, 2 * n - 1)
        {
            if (j - 1 < n)
                cnt[s[j - 1] % M]++;
            if (j - n >= 0)
                cnt[s[j - n] % M]--;
            ans += cnt[s[j] % M];
        }
        if (ans != b)
            fail("pedometer");
    }
    rep(D, 0, 3001) rep(d, 0, 121)
    {
        if (D > 400 && (D + d) % 5)
            continue;
        ll best = INF;
        rep(t, d, d + 200) best = min(best, t + D / (t + 1));
        ll r = 0;
        while ((r + 1) * (r + 1) <= D) r++;
        ll got = INF;
        rep(k, -2, 3)
        {
            ll t = max<ll>(d, r + k);
            got = min(got, t + D / (t + 1));
        }
        if (got != best)
            fail("rush hour");
    }
    rep(it, 500)
    {
        ll n = rnd(1, 6);
        vvll d(n, vll(n));
        rep(i, n) rep(j, n) d[i][j] = rnd(1, 20);
        vvll dp(1LL << n, vll(n, INF));
        rep(v, n) dp[1LL << v][v] = 0;
        rep(s, 1LL << n) rep(v, n)
        {
            if (dp[s][v] == INF)
                continue;
            rep(u, n)
            {
                if (s >> u & 1)
                    continue;
                chmin(dp[s | 1LL << u][u], dp[s][v] + d[v][u]);
            }
        }
        ll full = (1LL << n) - 1, ans = INF;
        rep(v, n) if (dp[full][v] != INF) chmin(ans, dp[full][v]);
        vll p(n);
        iota(p.begin(), p.end(), 0);
        ll best = INF;
        do
        {
            ll c = 0;
            rep(i, n - 1) c += d[p[i]][p[i + 1]];
            best = min(best, c);
        } while (next_permutation(p.begin(), p.end()));
        if (ans != best)
            fail("tsp free start");
    }
    rep(it, 300)
    {
        ll n = rnd(1, 7);
        vll good(1LL << n, 0);
        rep(t, 1, 1LL << n) good[t] = it == 0 ? 1 : rnd(0, 2) > 0;
        vll dp(1LL << n, 0);
        dp[0] = 1;
        rep(s, 1, 1LL << n)
        {
            ll low = s & -s;
            for (ll t = s; t > 0; t = (t - 1) & s)
                if ((t & low) && good[t])
                    dp[s] += dp[s ^ t];
        }
        ll c = 0;
        vll grp(n, 0);
        auto go = [&](auto &&self, ll i, ll k) -> void
        {
            if (i == n)
            {
                vll mk(k, 0);
                rep(v, n) mk[grp[v]] |= 1LL << v;
                bool okk = true;
                rep(g, k) if (!good[mk[g]]) okk = false;
                c += okk;
                return;
            }
            rep(g, k + 1)
            {
                grp[i] = g;
                self(self, i + 1, max(k, g + 1));
            }
        };
        go(go, 0, 0);
        if (dp[(1LL << n) - 1] != c)
            fail("partition count");
    }
    rep(it, 3000)
    {
        ll n = rnd(1, 7), k = rnd(1, n);
        vll a(n);
        rep(i, n) a[i] = rnd(0, 63);
        ll ans = 0;
        for (ll b = 5; b >= 0; b--)
        {
            ll allow = ans | ((1LL << b) - 1), c = 0;
            for (ll x : a)
                if ((x & ~allow) == 0)
                    c++;
            if (c < k)
                ans |= 1LL << b;
        }
        ll best = INF;
        rep(mk, 1, 1LL << n) if (popcnt(mk) == k)
        {
            ll o = 0;
            rep(i, n) if (mk >> i & 1) o |= a[i];
            best = min(best, o);
        }
        if (ans != best)
            fail("or min");
    }
    {
#include "pattern/cross_0.inc"
        auto convex = [&](const vpll &p)
        {
            ll n = p.size(), pos = 0, neg = 0;
            rep(i, n)
            {
                ll c = cross(p[i], p[(i + 1) % n], p[(i + 2) % n]);
                pos += c > 0, neg += c < 0;
            }
            return pos == 0 || neg == 0;
        };
        if (convex({{0, 0}, {4, 0}, {4, 4}, {3, 1}}) || !convex({{0, 0}, {4, 0}, {4, 4}, {0, 4}}))
            fail("convex");
        const vll dy = {0, 1, 0, -1, 1, 1, -1, -1}, dx = {1, 0, -1, 0, 1, -1, 1, -1};
        set<pll> st;
        rep(k, 8) st.insert({dy[k], dx[k]});
        if ((ll)st.size() != 8 || st.count({0, 0}))
            fail("8 dirs");
    }
}
int main()
{
    t_pairs();
    t_three();
    t_reach();
    t_cumsum();
    t_digit();
    t_game();
    t_claims();
    cout << "ok snippets forms4" << lf;
    return 0;
}
